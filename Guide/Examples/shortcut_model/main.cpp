//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Typed shortcut registry and reversible file transaction
//! ============================================================================
/// Target  Windows, Linux and macOS
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// A tagged scratch profile is published then restored to its original absent state.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace fs = std::filesystem;
struct NavigateAction {
    fs::path directory;
};
struct RunProgramAction {
    fs::path executable;
    std::vector<std::string> arguments;
};
struct ShellMacroAction {
    std::string dialect, source;
    bool trusted{};
};
struct ShortcutDefinition {
    std::string name;
    std::variant<NavigateAction, RunProgramAction, ShellMacroAction> action;
};
struct ShortcutNameValidator {
    static bool valid(std::string_view s) {
        if (s.empty() || s.size() > 48 || s.front() < 'a' || s.front() > 'z')
            return false;
        if (s == "cd" || s == "exit" || s == "exec")
            return false;
        for (char c : s)
            if (!(c >= 'a' && c <= 'z') && !(c >= '0' && c <= '9') && c != '_')
                return false;
        return true;
    }
};
class ShortcutRegistry {
  public:
    void insert(ShortcutDefinition item) {
        if (!ShortcutNameValidator::valid(item.name))
            throw std::invalid_argument("name");
        if (const auto *nav = std::get_if<NavigateAction>(&item.action);
            nav && !nav->directory.is_absolute())
            throw std::invalid_argument("directory");
        if (const auto *run = std::get_if<RunProgramAction>(&item.action)) {
            if (!run->executable.is_absolute())
                throw std::invalid_argument("executable");
            for (const auto &arg : run->arguments)
                if (arg.find('\0') != std::string::npos)
                    throw std::invalid_argument("argument");
        }
        if (const auto *macro = std::get_if<ShellMacroAction>(&item.action);
            macro && (!macro->trusted || macro->source.size() > 32768 ||
                      macro->source.find('\0') != std::string::npos ||
                      (macro->dialect != "bash" && macro->dialect != "pwsh")))
            throw std::invalid_argument("macro policy");
        auto name = item.name;
        if (!items_.emplace(std::move(name), std::move(item)).second)
            throw std::invalid_argument("duplicate");
    }
    const ShortcutDefinition &find(const std::string &name) const {
        return items_.at(name);
    }

  private:
    std::map<std::string, ShortcutDefinition> items_;
};
class StartupFileLock {
  public:
    explicit StartupFileLock(fs::path p) : path(std::move(p)) {
        if (!fs::create_directory(path))
            throw std::runtime_error("startup file is busy");
    }
    StartupFileLock(const StartupFileLock &) = delete;
    ~StartupFileLock() {
        std::error_code ignored;
        fs::remove(path, ignored);
    }
    fs::path path;
};
using Contents = std::optional<std::string>;
struct InstallReceipt {
    fs::path target;
    Contents before;
    std::string after;
};

Contents current(const fs::path &target) {
    std::error_code ec;
    const auto status = fs::symlink_status(target, ec);
    if (status.type() == fs::file_type::not_found)
        return std::nullopt;
    if (ec || !fs::is_regular_file(status))
        throw std::runtime_error("unsafe target");
    constexpr std::size_t limit = 1 << 20;
    std::ifstream input(target, std::ios::binary);
    if (!input)
        throw std::runtime_error("open profile");
    std::string result(limit + 1, '\0');
    input.read(result.data(), static_cast<std::streamsize>(result.size()));
    if (input.bad() || !input.eof())
        throw std::runtime_error("profile read or size");
    result.resize(static_cast<std::size_t>(input.gcount()));
    return result;
}
void publish(const fs::path &stage, const fs::path &target, const Contents &expected,
             std::string_view text) {
    if (text.size() > (1 << 20))
        throw std::length_error("profile size");
    try {
        {
            std::ofstream stream(stage, std::ios::binary);
            stream.write(text.data(), static_cast<std::streamsize>(text.size()));
            stream.close();
            if (!stream)
                throw std::runtime_error("stage write");
        }
        if (current(target) != expected)
            throw std::runtime_error("profile changed");
        if (expected)
            fs::permissions(stage, fs::status(target).permissions());
        fs::rename(stage, target);
    } catch (...) {
        std::error_code ignored;
        fs::remove(stage, ignored);
        throw;
    }
}
fs::path lock_path(fs::path target) {
    target += ".ccref-lock";
    return target;
}
struct ShortcutInstaller {
    static InstallReceipt apply(const fs::path &target, std::string text) {
        StartupFileLock lock(lock_path(target));
        InstallReceipt receipt{target, current(target), std::move(text)};
        if (receipt.before != receipt.after)
            publish(lock.path / "stage", target, receipt.before, receipt.after);
        return receipt;
    }
};
struct RollbackPlan {
    static void apply(const InstallReceipt &receipt) {
        StartupFileLock lock(lock_path(receipt.target));
        if (current(receipt.target) != receipt.after)
            throw std::runtime_error("conflict");
        if (receipt.before)
            publish(lock.path / "stage", receipt.target, receipt.after, *receipt.before);
        else if (!fs::remove(receipt.target))
            throw std::runtime_error("missing target");
    }
};

int main(int argc, char **argv) try {
    if (argc != 2 || !fs::create_directory(argv[1]))
        return 2;
    const auto root = fs::absolute(argv[1]);
    ShortcutRegistry registry;
    registry.insert({"goto_proj", NavigateAction{root}});
    registry.insert({"launch", RunProgramAction{root / "demo", {"two words"}}});
    registry.insert({"trusted_macro", ShellMacroAction{"bash", "printf 'hello\\n'", true}});
    if (std::get<NavigateAction>(registry.find("goto_proj").action).directory != root)
        return 1;
    const auto profile = root / "fixture.rc";
    const auto install = ShortcutInstaller::apply(profile, "# managed\n");
    if (current(profile) != install.after)
        return 1;
    RollbackPlan::apply(install);
    return current(profile).has_value() ? 1 : 0;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
