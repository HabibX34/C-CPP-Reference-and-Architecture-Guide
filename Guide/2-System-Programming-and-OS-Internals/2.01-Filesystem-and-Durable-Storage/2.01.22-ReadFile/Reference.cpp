//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.22] ReadFile
//! ============================================================================
/// Index category: Win32 File Handles
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI ReadFile(HANDLE file, LPVOID buffer, DWORD bytesToRead, LPDWORD bytesRead, LPOVERLAPPED overlapped);

//! Definition and cost
/// Transfers data from a handle. Overlapped operations can complete after the call returns.

//! Parameters, return value and failure states
/// Provide a buffer of at least bytesToRead and the correct mode-specific arguments. Keep
/// overlapped storage alive to completion.
/// Returns BOOL. ERROR_IO_PENDING is a pending completion for overlapped use. Interpret EOF
/// according to handle and mode.

//! Platform and build
/// Windows · local volume
/// From the repository root: cmake --build build --target guide_2_01_22
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.22-ReadFile/Example.cpp
