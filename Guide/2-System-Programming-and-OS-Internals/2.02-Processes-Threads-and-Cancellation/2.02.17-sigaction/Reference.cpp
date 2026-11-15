//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.17] sigaction
//! ============================================================================
/// Index category: Environment and Signals
/// Header / Library: <cstdlib>, <stdlib.h>, <signal.h> · POSIX libc

//! Signature / Prototype
/// int sigaction(int sig, const struct sigaction* act, struct sigaction* oact);

//! Definition and cost
/// Installs or queries a signal disposition with explicit masking and flags.

//! Parameters, return value and failure states
/// Pass a signal, optional new action and optional previous-action output. Keep asynchronous
/// handlers restricted to safe operations.
/// Returns 0 or -1 with errno. SIGKILL and SIGSTOP cannot be caught or ignored.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_2_02_17
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.17-sigaction/Example.cpp
