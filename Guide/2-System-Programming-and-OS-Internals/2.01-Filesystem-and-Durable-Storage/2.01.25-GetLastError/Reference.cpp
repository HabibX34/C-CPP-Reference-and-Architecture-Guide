//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.25] GetLastError
//! ============================================================================
/// Index category: Win32 File Handles
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// DWORD WINAPI GetLastError(void);

//! Definition and cost
/// Reads a per-thread Win32 error value. Other APIs can overwrite it on the same thread.

//! Parameters, return value and failure states
/// Call immediately after a function reports a documented failure or documented last-error
/// success case.
/// Returns a DWORD. Interpret it using the call's documented error convention.

//! Platform and build
/// Windows · local volume
/// From the repository root: cmake --build build --target guide_2_01_25
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.25-GetLastError/Example.cpp
