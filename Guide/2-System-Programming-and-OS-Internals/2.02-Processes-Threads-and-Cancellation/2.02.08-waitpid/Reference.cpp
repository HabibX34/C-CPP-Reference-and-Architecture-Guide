//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.08] waitpid
//! ============================================================================
/// Index category: Exit Status and Reaping
/// Header / Library: <sys/wait.h> and <signal.h> · POSIX libc

//! Signature / Prototype
/// pid_t waitpid(pid_t pid, int* stat_loc, int options);

//! Definition and cost
/// Waits for or polls a child's state and can reap a terminated child. The status word encodes
/// exit or signal information.

//! Parameters, return value and failure states
/// Select a PID or group with documented semantics, and use WNOHANG for polling. Retry EINTR when
/// appropriate.
/// Returns the observed PID, 0 for no available state with WNOHANG, or -1 with errno.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_2_02_08
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.08-waitpid/Example.cpp
