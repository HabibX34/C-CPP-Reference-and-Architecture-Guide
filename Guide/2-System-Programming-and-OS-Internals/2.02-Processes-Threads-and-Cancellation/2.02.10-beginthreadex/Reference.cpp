//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.10] _beginthreadex
//! ============================================================================
/// Index category: Native Worker Threads
/// Header / Library: <process.h> · Universal CRT

//! Signature / Prototype
/// uintptr_t __cdecl _beginthreadex(void* security, unsigned stackSize, unsigned (__stdcall *start)(void*), void* arg, unsigned flags, unsigned* threadId);

//! Definition and cost
/// Starts a native thread with CRT initialization appropriate to the runtime.

//! Parameters, return value and failure states
/// Supply a compatible __stdcall entry point and owned argument state. Catch exceptions inside
/// the thread function.
/// Returns a handle as uintptr_t, or 0 on failure. The caller closes the handle after use.

//! Platform and build
/// Windows
/// From the repository root: cmake --build build --target guide_2_02_10
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.10-beginthreadex/Example.cpp
