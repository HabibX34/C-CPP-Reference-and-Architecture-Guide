//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.19] AssignProcessToJobObject
//! ============================================================================
/// Index category: Process Supervision
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI AssignProcessToJobObject(HANDLE job, HANDLE process);

//! Definition and cost
/// Associates a process with a Job. Nested jobs and process restrictions can affect assignment.

//! Parameters, return value and failure states
/// Pass the job and a process handle with required rights. Assign a suspended child before
/// allowing it to create descendants.
/// Returns BOOL. Handle assignment failure and terminate or release the suspended child safely.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_2_02_19
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.19-AssignProcessToJobObject/Example.cpp
