//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.09] kill
//! ============================================================================
/// Index category: Exit Status and Reaping
/// Header / Library: <sys/wait.h> and <signal.h> · POSIX libc

//! Signature / Prototype
/// int kill(pid_t pid, int sig);

//! Definition and cost
/// Requests signal delivery to a process or process group. A negative group operand selects the
/// group according to POSIX rules.

//! Parameters, return value and failure states
/// Pass a known PID or an owned group and signal. Use a signal-0 probe only for its limited
/// existence and permission semantics.
/// Returns 0 or -1 with errno. Successful delivery does not establish process exit.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_2_02_09
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.09-kill/Example.cpp
