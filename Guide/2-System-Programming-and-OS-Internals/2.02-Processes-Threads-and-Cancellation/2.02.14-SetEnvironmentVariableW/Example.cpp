//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.14] SetEnvironmentVariableW — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: The worker writes its result, the parent waits, and the process-local test variable
/// is removed.
/// Expected result: The worker writes its result, the parent waits, and the process-local test
/// variable is removed.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/win_proc/main.cpp
/// Platform: Windows
/// Build target: guide_2_02_14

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
            /// [2.02.13] GetEnvironmentVariableW: Reads a value from the current process environment. A
            /// sizing call and value call can observe different concurrent states.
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

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() try {
    //# [2.02.14] SetEnvironmentVariableW: Updates the current process environment. A null value
    //# deletes the variable.
    if (!SetEnvironmentVariableW(L"CCREF_WORKER_DEMO", L"ready"))
        win_error("SetEnvironmentVariableW");
    if (environment(L"CCREF_WORKER_DEMO") != L"ready")
        return 1;
    int result = 0;
    /// [2.02.10] _beginthreadex: Starts a native thread with CRT initialization appropriate to the
    /// runtime.
    const auto native = _beginthreadex(nullptr, 0, worker, &result, 0, nullptr);
    if (!native)
        throw std::system_error(errno, std::generic_category(), "_beginthreadex");
    Handle thread(reinterpret_cast<HANDLE>(native));
    if (WaitForSingleObject(thread.get(), INFINITE) != WAIT_OBJECT_0)
        win_error("WaitForSingleObject");
    if (!SetEnvironmentVariableW(L"CCREF_WORKER_DEMO", nullptr))
        win_error("delete variable");
    return result == 23 ? 0 : 1;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
