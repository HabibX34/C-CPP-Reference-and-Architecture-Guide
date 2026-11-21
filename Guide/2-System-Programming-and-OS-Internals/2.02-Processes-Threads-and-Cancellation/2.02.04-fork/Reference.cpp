//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.04] fork
//! ============================================================================
/// Index category: Process Creation
/// Header / Library: <spawn.h> and <unistd.h> · POSIX libc

//! Signature / Prototype
/// pid_t fork(void);

//! Definition and cost
/// Creates a child with inherited process state and descriptor references. In a multithreaded
/// process the child begins with only the calling thread.

//! Parameters, return value and failure states
/// Takes no arguments. Restrict the child to async-signal-safe actions before exec or _exit in
/// the multithreaded case.
/// Returns the child PID in the parent, 0 in the child, or -1 with errno on failure.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_2_02_04
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.04-fork/Example.cpp
