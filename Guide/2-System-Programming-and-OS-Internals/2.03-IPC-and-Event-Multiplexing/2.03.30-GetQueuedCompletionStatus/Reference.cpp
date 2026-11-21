//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.30] GetQueuedCompletionStatus
//! ============================================================================
/// Index category: Windows Completion
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI GetQueuedCompletionStatus(HANDLE port, LPDWORD bytes, PULONG_PTR key, LPOVERLAPPED* operation, DWORD milliseconds);

//! Definition and cost
/// Dequeues a completion or waits for a timeout. Failure with a nonnull operation identifies a
/// completed operation that failed.

//! Parameters, return value and failure states
/// Pass a port, writable outputs and a timeout. Discriminate a failed operation from absence of a
/// packet.
/// Returns BOOL. Capture GetLastError immediately and retain OVERLAPPED ownership through
/// dequeue.

//! Platform and build
/// Windows
/// From the repository root: cmake --build build --target guide_2_03_30
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.30-GetQueuedCompletionStatus/Example.cpp
