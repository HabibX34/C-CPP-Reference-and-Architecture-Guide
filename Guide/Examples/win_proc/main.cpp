//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Win32 environment and native worker
//! ============================================================================
/// Target  Windows
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The worker writes its result, the parent waits, and the process-local test variable is removed.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include "win_handle.hpp"
#include <cerrno>
#include <iostream>
#include <process.h>
#include <stdexcept>
#include <string>
#include <vector>

unsigned __stdcall worker(void *data) noexcept {
    *static_cast<int *>(data) = 23;
    return 0;
}

std::wstring environment(const wchar_t *name) {
    std::vector<wchar_t> buffer(64);
    for (;;) {
        SetLastError(ERROR_SUCCESS);
        const DWORD n =
            GetEnvironmentVariableW(name, buffer.data(), static_cast<DWORD>(buffer.size()));
        if (!n) {
            const DWORD code = GetLastError();
            if (code == ERROR_SUCCESS)
                return {};
            win_error("GetEnvironmentVariableW", code);
        }
        if (n < buffer.size())
            return {buffer.data(), n};
        if (n > 32768)
            throw std::length_error("environment value");
        buffer.resize(n);
    }
}

int main() try {
    if (!SetEnvironmentVariableW(L"CCREF_WORKER_DEMO", L"ready"))
        win_error("SetEnvironmentVariableW");
    if (environment(L"CCREF_WORKER_DEMO") != L"ready")
        return 1;
    int result = 0;
    const auto native = _beginthreadex(nullptr, 0, worker, &result, 0, nullptr);
    if (!native)
        throw std::system_error(errno, std::generic_category(), "_beginthreadex");
    Handle thread(reinterpret_cast<HANDLE>(native));
    if (WaitForSingleObject(thread.get(), INFINITE) != WAIT_OBJECT_0)
        win_error("WaitForSingleObject");
    if (!SetEnvironmentVariableW(L"CCREF_WORKER_DEMO", nullptr))
        win_error("delete variable");
    return result == 23 ? 0 : 1;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
