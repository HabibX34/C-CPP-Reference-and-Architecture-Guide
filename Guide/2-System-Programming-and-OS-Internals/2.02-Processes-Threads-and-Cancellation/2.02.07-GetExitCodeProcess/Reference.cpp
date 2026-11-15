//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.07] GetExitCodeProcess
//! ============================================================================
/// Index category: Exit Status and Reaping
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI GetExitCodeProcess(HANDLE hProcess, LPDWORD lpExitCode);

//! Definition and cost
/// Reads the process exit status, or STILL_ACTIVE while it is executing.

//! Parameters, return value and failure states
/// Pass a query-capable handle and writable DWORD. Wait first when distinguishing completion from
/// a process using the same numeric code.
/// Returns BOOL and fills the code on success. Capture last error on failure.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_2_02_07
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.07-GetExitCodeProcess/Example.cpp
