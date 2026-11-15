//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.13] GetEnvironmentVariableW
//! ============================================================================
/// Index category: Environment and Signals
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// DWORD WINAPI GetEnvironmentVariableW(LPCWSTR name, LPWSTR buffer, DWORD size);

//! Definition and cost
/// Reads a value from the current process environment. A sizing call and value call can observe
/// different concurrent states.

//! Parameters, return value and failure states
/// Pass the variable name and a capacity measured in WCHAR units. Use a resize loop when changes
/// are possible.
/// Success returns copied characters excluding null. Insufficient capacity returns the required
/// count including null. Zero needs documented last-error handling.

//! Platform and build
/// Windows
/// From the repository root: cmake --build build --target guide_2_02_13
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.13-GetEnvironmentVariableW/Example.cpp
