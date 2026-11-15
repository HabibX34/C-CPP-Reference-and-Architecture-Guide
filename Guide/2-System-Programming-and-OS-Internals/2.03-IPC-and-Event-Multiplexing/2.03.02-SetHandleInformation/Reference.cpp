//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.02] SetHandleInformation
//! ============================================================================
/// Index category: Anonymous Pipes
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI SetHandleInformation(HANDLE object, DWORD mask, DWORD flags);

//! Definition and cost
/// Updates selected handle flags, including inheritance. It changes the handle entry in the
/// caller's process.

//! Parameters, return value and failure states
/// Pass the handle and mask. Clear HANDLE_FLAG_INHERIT on parent-only endpoints.
/// Returns BOOL. Configure before launching a child.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_2_03_02
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.02-SetHandleInformation/Example.cpp
