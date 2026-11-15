//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.04.09] CmdAutoRunInstaller — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Preview is the default test mode. The command builder quotes a constrained absolute
/// macro-file path. Installation owns one HKCU AutoRun value and refuses to replace a foreign
/// value. DOSKEY macros expand in interactive CMD; cmd.exe /d bypasses AutoRun.
/// Expected result: Place the macro file at the chosen path and use a disposable Windows user for
/// the install test. Open a fresh interactive CMD after install and removal. cmd.exe /d bypasses
/// AutoRun.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/cmd_install/main.cpp
/// Platform: Windows · interactive CMD
/// Build target: guide_3_04_09

#include "win_handle.hpp"
#include <filesystem>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

constexpr wchar_t key_name[] = L"Software\\Microsoft\\Command Processor";
constexpr wchar_t value_name[] = L"AutoRun";
void reg_check(LSTATUS status, const char *operation) {
    if (status != ERROR_SUCCESS)
        win_error(operation, static_cast<DWORD>(status));
}
struct Key {
    HKEY value{};
    ~Key() {
        if (value)
            /// [3.04.06] RegCloseKey: Releases the opened registry key reference. Predefined roots are
            /// handled under the registry API's rules.
            RegCloseKey(value);
    }
};
struct Stored {
    DWORD type;
    std::wstring text;
};

std::optional<Stored> existing(HKEY key) {
    constexpr DWORD flags = RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND;
    DWORD bytes{}, type{};
    /// [3.04.05] RegGetValueW: Reads a registry value with optional type filtering. A null data
    /// pointer can query the byte count before reading.
    const auto first = RegGetValueW(key, nullptr, value_name, flags, &type, nullptr, &bytes);
    if (first == ERROR_FILE_NOT_FOUND)
        return std::nullopt;
    reg_check(first, "RegGetValueW size");
    if (!bytes || bytes > 65536 || bytes % sizeof(wchar_t))
        throw std::runtime_error("invalid AutoRun size");
    std::vector<wchar_t> buffer(bytes / sizeof(wchar_t) + 1, L'\0');
    bytes = static_cast<DWORD>(buffer.size() * sizeof(wchar_t));
    reg_check(RegGetValueW(key, nullptr, value_name, flags, &type, buffer.data(), &bytes),
              "RegGetValueW data");
    const std::size_t units = bytes / sizeof(wchar_t);
    if (!units || buffer[units - 1] != L'\0' ||
        std::wstring_view(buffer.data(), units - 1).find(L'\0') != std::wstring_view::npos)
        throw std::runtime_error("invalid AutoRun terminator");
    return Stored{type, std::wstring(buffer.data(), units - 1)};
}
//# [3.04.09] CmdAutoRunInstaller: Generates a bounded DOSKEY loader command, refuses to replace a
//# foreign AutoRun value and uninstalls only its exact value.
struct CmdAutoRunInstaller {
    /// [3.04.01] cmd.exe /d: Disables Command Processor AutoRun for the process. This makes
    /// controlled noninteractive shell invocations independent of interactive macro bootstrap.
    /// [3.04.02] doskey /macrofile: Loads DOSKEY macro definitions into the console session. Macro
    /// availability depends on the executable and interactive console input behavior.
    /// [3.04.03] cd /d: Changes the current drive and directory in CMD. It runs as a shell builtin.
    static std::wstring command(const std::filesystem::path &file) {
        const auto &path = file.native();
        if (!file.is_absolute() || path.size() < 4 || path.size() > 2000 || path[1] != L':' ||
            path[2] != L'\\')
            throw std::invalid_argument("expected a drive-rooted macro file");
        constexpr std::wstring_view chars =
            L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 _.-:\\";
        if (path.find_first_not_of(chars) != std::wstring::npos ||
            path.find(L':', 2) != std::wstring::npos)
            throw std::invalid_argument("unsupported CMD path");
        wchar_t system[MAX_PATH]{};
        const auto n = GetSystemDirectoryW(system, MAX_PATH);
        if (!n || n >= MAX_PATH)
            win_error("GetSystemDirectoryW");
        const auto exe = std::filesystem::path(system) / L"doskey.exe";
        if (exe.native().find_first_not_of(chars) != std::wstring::npos)
            throw std::runtime_error("unsupported system path");
        return L"\"" + exe.native() + L"\" /macrofile=\"" + path + L"\"";
    }
    static void edit(std::wstring_view action, const std::filesystem::path &file) {
        const auto expected = command(file);
        if (action == L"preview") {
            std::wcout << expected << L'\n';
            return;
        }
        if (action != L"install" && action != L"remove")
            throw std::invalid_argument("action");
        if (action == L"install" && !std::filesystem::is_regular_file(file))
            throw std::invalid_argument("macro file does not exist");

        Handle lock(CreateMutexW(nullptr, FALSE, L"Local\\CCRef_AutoRun_v1"));
        if (!lock)
            win_error("CreateMutexW");
        const auto status = WaitForSingleObject(lock.get(), 5000);
        if (status != WAIT_OBJECT_0 && status != WAIT_ABANDONED)
            throw std::runtime_error("AutoRun editor busy");
        struct Unlock {
            HANDLE mutex;
            ~Unlock() {
                ReleaseMutex(mutex);
            }
        } unlock{lock.get()};

        Key key;
        constexpr REGSAM rights = KEY_QUERY_VALUE | KEY_SET_VALUE;
        if (action == L"install") {
            DWORD disposition{};
            /// [3.04.04] RegCreateKeyExW: Opens or creates a registry key with requested access. The
            /// disposition can distinguish newly created and existing keys.
            reg_check(RegCreateKeyExW(HKEY_CURRENT_USER, key_name, 0, nullptr,
                                      REG_OPTION_NON_VOLATILE, rights, nullptr, &key.value,
                                      &disposition),
                      "RegCreateKeyExW");
        } else {
            const auto opened = RegOpenKeyExW(HKEY_CURRENT_USER, key_name, 0, rights, &key.value);
            if (opened == ERROR_FILE_NOT_FOUND)
                return;
            reg_check(opened, "RegOpenKeyExW");
        }
        const auto old = existing(key.value);
        if (old && (old->type != REG_SZ || old->text != expected))
            throw std::runtime_error("foreign AutoRun value");
        if (action == L"remove") {
            if (old)
                /// [3.04.08] RegDeleteValueW: Removes one value from the opened key. The parent key and unrelated
                /// values remain available.
                reg_check(RegDeleteValueW(key.value, value_name), "RegDeleteValueW");
        } else if (!old) {
            const auto bytes = static_cast<DWORD>((expected.size() + 1) * sizeof(wchar_t));
            /// [3.04.07] RegSetValueExW: Sets a typed registry value. Writing AutoRun changes behavior of
            /// later CMD startups under the configured scope.
            reg_check(RegSetValueExW(key.value, value_name, 0, REG_SZ,
                                     reinterpret_cast<const BYTE *>(expected.c_str()), bytes),
                      "RegSetValueExW");
            const auto check = existing(key.value);
            if (!check || check->type != REG_SZ || check->text != expected)
                throw std::runtime_error("AutoRun verification conflict");
        }
    }
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int wmain(int argc, wchar_t **argv) try {
    if (argc != 3)
        return 2;
    CmdAutoRunInstaller::edit(argv[1], argv[2]);
    return 0;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
