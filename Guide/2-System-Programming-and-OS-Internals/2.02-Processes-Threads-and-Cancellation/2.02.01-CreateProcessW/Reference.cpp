//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.01] CreateProcessW
//! ============================================================================
/// Index category: Process Creation
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI CreateProcessW(LPCWSTR app, LPWSTR commandLine, LPSECURITY_ATTRIBUTES processAttributes, LPSECURITY_ATTRIBUTES threadAttributes, BOOL inherit, DWORD flags, LPVOID environment, LPCWSTR cwd, LPSTARTUPINFOW startup, LPPROCESS_INFORMATION process);

//! Definition and cost
/// Creates a process and primary thread. The system can modify the command-line buffer. The new
/// process parses its own command line.

//! Parameters, return value and failure states
/// Pass an explicit executable path, writable command line, optional environment and current
/// directory, and initialized startup structures.
/// Nonzero means launch succeeded. Close both returned handles. The process exit code is
/// retrieved separately.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_2_02_01
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.01-CreateProcessW/Example.cpp
