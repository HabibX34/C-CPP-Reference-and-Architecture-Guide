//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.10] FlushFileBuffers — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Wide paths cross the Win32 boundary. The Handle owner closes each kernel handle.
/// Flush the replacement before publishing it; a flush and a namespace replacement have separate
/// failure states.
/// Expected result: The target contains new and the backup contains old. A replacement failure
/// can need path reconciliation.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/win_files/main.cpp
/// Platform: Windows · local volume
/// Build target: guide_2_01_10

#include "win_handle.hpp"
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string_view>

void stage(const std::filesystem::path &name, std::string_view data) {
    /// [2.01.21] CreateFileW: Opens or creates a Windows file or other supported named object. Share
    /// flags constrain competing opens.
    Handle file(CreateFileW(name.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                            FILE_ATTRIBUTE_NORMAL, nullptr));
    if (!file)
        win_error("CreateFileW");
    while (!data.empty()) {
        DWORD bytes{};
        /// [2.01.23] WriteFile: Transfers bytes to a handle. Completion and durability are separate
        /// concerns.
        if (!WriteFile(file.get(), data.data(), static_cast<DWORD>(data.size()), &bytes, nullptr))
            win_error("WriteFile");
        if (!bytes)
            throw std::runtime_error("short write");
        data.remove_prefix(bytes);
    }
    //# [2.01.10] FlushFileBuffers: Flushes buffered information for a handle according to its
    //# underlying object. File flushing can block and is distinct from replacing the directory entry.
    if (!FlushFileBuffers(file.get()))
        win_error("FlushFileBuffers");
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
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
    /// [2.01.11] ReplaceFileW: Replaces an existing file with another and applies the documented
    /// metadata and backup policy.
    if (!ReplaceFileW(target.c_str(), staged.c_str(), backup.c_str(), 0, nullptr, nullptr))
        win_error("ReplaceFileW");
    Handle file(CreateFileW(target.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                            FILE_ATTRIBUTE_NORMAL, nullptr));
    if (!file)
        win_error("CreateFileW");
    char bytes[3]{};
    DWORD n{};
    /// [2.01.22] ReadFile: Transfers data from a handle. Overlapped operations can complete after the
    /// call returns.
    if (!ReadFile(file.get(), bytes, sizeof bytes, &n, nullptr))
        win_error("ReadFile");
    return n == 3 && std::string_view(bytes, n) == "new" ? 0 : 1;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
