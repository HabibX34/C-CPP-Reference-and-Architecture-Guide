//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.16] setenv
//! ============================================================================
/// Index category: Environment and Signals
/// Header / Library: <cstdlib>, <stdlib.h>, <signal.h> · POSIX libc

//! Signature / Prototype
/// int setenv(const char* envname, const char* envval, int overwrite);

//! Definition and cost
/// Copies a value into the process environment. Unlike putenv, it does not borrow the caller's
/// input buffer.

//! Parameters, return value and failure states
/// Pass a valid name without equals, a value and an overwrite flag. Mutate before launching other
/// environment readers.
/// Returns 0 or -1 with errno.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_2_02_16
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.16-setenv/Example.cpp
