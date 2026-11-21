//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.23] WriteFile
//! ============================================================================
/// Index category: Win32 File Handles
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI WriteFile(HANDLE file, LPCVOID buffer, DWORD bytesToWrite, LPDWORD bytesWritten, LPOVERLAPPED overlapped);

//! Definition and cost
/// Transfers bytes to a handle. Completion and durability are separate concerns.

//! Parameters, return value and failure states
/// Pass bounded bytes and mode-specific count or OVERLAPPED storage. Preserve buffer ownership
/// until completion.
/// Returns BOOL. Capture completed byte count and handle pending or failure correctly.

//! Platform and build
/// Windows · local volume
/// From the repository root: cmake --build build --target guide_2_01_23
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.23-WriteFile/Example.cpp
