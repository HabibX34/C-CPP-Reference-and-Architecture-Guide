//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.18] CreateJobObjectW
//! ============================================================================
/// Index category: Process Supervision
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// HANDLE WINAPI CreateJobObjectW(LPSECURITY_ATTRIBUTES attributes, LPCWSTR name);

//! Definition and cost
/// Creates or opens a Job object used to manage a set of processes. An unnamed job avoids a
/// named-object lookup.

//! Parameters, return value and failure states
/// Pass optional security attributes and name. Set a deliberate lifetime policy before assigning
/// children.
/// Returns a handle or null. Closing the last handle with KILL_ON_JOB_CLOSE configured terminates
/// associated processes.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_2_02_18
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.18-CreateJobObjectW/Example.cpp
