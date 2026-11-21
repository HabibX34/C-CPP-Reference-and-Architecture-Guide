//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.15] getenv
//! ============================================================================
/// Index category: Environment and Signals
/// Header / Library: <cstdlib>, <stdlib.h>, <signal.h> · POSIX libc

//! Signature / Prototype
/// char* getenv(const char* name);

//! Definition and cost
/// Returns a borrowed string in the process environment. Later environment mutation can
/// invalidate the result.

//! Parameters, return value and failure states
/// Use a null-terminated variable name. Copy the returned value when you need independent
/// lifetime.
/// Returns a pointer or null for absence. Avoid modifying the returned storage.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_2_02_15
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.15-getenv/Example.cpp
