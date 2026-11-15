//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.24] CloseHandle
//! ============================================================================
/// Index category: Win32 File Handles
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI CloseHandle(HANDLE hObject);

//! Definition and cost
/// Releases one handle to a supported kernel object. The object can live until all references are
/// released.

//! Parameters, return value and failure states
/// Pass the correct owned handle. Registry keys, find handles and sockets use separate release
/// APIs.
/// Returns BOOL. Closing a handle while another thread waits on it can violate the wait contract.

//! Platform and build
/// Windows · local volume
/// From the repository root: cmake --build build --target guide_2_01_24
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.24-CloseHandle/Example.cpp
