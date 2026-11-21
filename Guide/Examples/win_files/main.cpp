//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Win32 staged replacement and backup
//! ============================================================================
/// Target  Windows · local volume
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The target contains new and the backup contains old. A replacement failure can need path
/// reconciliation.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include "win_handle.hpp"
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string_view>

void stage(const std::filesystem::path &name, std::string_view data) {
    Handle file(CreateFileW(name.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                            FILE_ATTRIBUTE_NORMAL, nullptr));
    if (!file)
        win_error("CreateFileW");
    while (!data.empty()) {
        DWORD bytes{};
        if (!WriteFile(file.get(), data.data(), static_cast<DWORD>(data.size()), &bytes, nullptr))
            win_error("WriteFile");
        if (!bytes)
            throw std::runtime_error("short write");
        data.remove_prefix(bytes);
    }
    if (!FlushFileBuffers(file.get()))
        win_error("FlushFileBuffers");
}

int wmain(int argc, wchar_t **argv) try {
    if (argc != 2)
        return 2;
    const std::filesystem::path root(argv[1]);
    if (!std::filesystem::create_directory(root))
        return 2;
    const auto target = root / L"current.bin";
    const auto staged = root / L"pending.bin";
    const auto backup = root / L"previous.bin";
    stage(target, "old");
    stage(staged, "new");
    if (!ReplaceFileW(target.c_str(), staged.c_str(), backup.c_str(), 0, nullptr, nullptr))
        win_error("ReplaceFileW");
    Handle file(CreateFileW(target.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                            FILE_ATTRIBUTE_NORMAL, nullptr));
    if (!file)
        win_error("CreateFileW");
    char bytes[3]{};
    DWORD n{};
    if (!ReadFile(file.get(), bytes, sizeof bytes, &n, nullptr))
        win_error("ReadFile");
    return n == 3 && std::string_view(bytes, n) == "new" ? 0 : 1;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
