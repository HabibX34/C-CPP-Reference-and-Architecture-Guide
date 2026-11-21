//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.06] WaitForSingleObject
//! ============================================================================
/// Index category: Exit Status and Reaping
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// DWORD WINAPI WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);

//! Definition and cost
/// Waits for a waitable handle's state or a deadline. A signaled process handle indicates
/// termination.

//! Parameters, return value and failure states
/// Pass a valid handle with synchronization access and a millisecond timeout. A GUI thread needs
/// message-aware waiting or a worker.
/// WAIT_OBJECT_0, WAIT_TIMEOUT, WAIT_FAILED or a type-specific status such as WAIT_ABANDONED.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_2_02_06
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.06-WaitForSingleObject/Example.cpp
