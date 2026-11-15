//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.21] CreateFileW
//! ============================================================================
/// Index category: Win32 File Handles
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// HANDLE WINAPI CreateFileW(LPCWSTR name, DWORD access, DWORD share, LPSECURITY_ATTRIBUTES security, DWORD disposition, DWORD flags, HANDLE templateFile);

//! Definition and cost
/// Opens or creates a Windows file or other supported named object. Share flags constrain
/// competing opens.

//! Parameters, return value and failure states
/// Use an explicit wide path, access, sharing, creation disposition and flags. Set
/// FILE_FLAG_OVERLAPPED only with compatible I/O handling.
/// Returns a handle or INVALID_HANDLE_VALUE. Some successful create dispositions also set a
/// documented last error.

//! Platform and build
/// Windows · local volume
/// From the repository root: cmake --build build --target guide_2_01_21
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.21-CreateFileW/Example.cpp
