//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.31] CancelIoEx
//! ============================================================================
/// Index category: Windows Completion
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI CancelIoEx(HANDLE file, LPOVERLAPPED operation);

//! Definition and cost
/// Requests cancellation of matching pending operations. Completion can still succeed if the
/// operation finishes first.

//! Parameters, return value and failure states
/// Pass a handle and optionally one operation pointer. Continue draining completion afterward.
/// Returns BOOL. ERROR_NOT_FOUND can mean no matching operation remains. Cancelled completions
/// can carry ERROR_OPERATION_ABORTED.

//! Platform and build
/// Windows
/// From the repository root: cmake --build build --target guide_2_03_31
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.31-CancelIoEx/Example.cpp
