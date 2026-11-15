//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.29] CreateIoCompletionPort
//! ============================================================================
/// Index category: Windows Completion
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// HANDLE WINAPI CreateIoCompletionPort(HANDLE file, HANDLE existing, ULONG_PTR key, DWORD concurrency);

//! Definition and cost
/// Creates an IOCP or associates an overlapped handle with an existing port. Completion packets
/// carry the key and operation pointer.

//! Parameters, return value and failure states
/// Supply an overlapped handle or INVALID_HANDLE_VALUE for creation without association. Choose
/// concurrency and key deliberately.
/// Returns a port handle or null. Keep association and operation state valid until packets are
/// drained.

//! Platform and build
/// Windows
/// From the repository root: cmake --build build --target guide_2_03_29
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.29-CreateIoCompletionPort/Example.cpp
