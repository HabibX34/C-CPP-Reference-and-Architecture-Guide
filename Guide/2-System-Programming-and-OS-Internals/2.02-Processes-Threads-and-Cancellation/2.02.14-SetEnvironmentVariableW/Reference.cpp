//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.14] SetEnvironmentVariableW
//! ============================================================================
/// Index category: Environment and Signals
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI SetEnvironmentVariableW(LPCWSTR name, LPCWSTR value);

//! Definition and cost
/// Updates the current process environment. A null value deletes the variable.

//! Parameters, return value and failure states
/// Pass a validated name and optional wide value. Serialize process-global mutation with other
/// environment users.
/// Returns BOOL. Existing child processes retain their own environment.

//! Platform and build
/// Windows
/// From the repository root: cmake --build build --target guide_2_02_14
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.14-SetEnvironmentVariableW/Example.cpp
