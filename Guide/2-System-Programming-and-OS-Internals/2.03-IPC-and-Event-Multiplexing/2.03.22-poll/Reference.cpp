//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.22] poll
//! ============================================================================
/// Index category: Portable Readiness
/// Header / Library: <sys/mman.h> and <fcntl.h> · POSIX libc

//! Signature / Prototype
/// int poll(struct pollfd fds[], nfds_t nfds, int timeout);

//! Definition and cost
/// Waits for readiness across a descriptor array. Readiness allows attempting an operation
/// without assuming a whole frame will fit.

//! Parameters, return value and failure states
/// Pass requested events, count and timeout in milliseconds. Inspect revents, including hangup
/// and error flags.
/// Returns the number of entries with reported events, 0 for timeout, or -1 with errno.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_22
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.22-poll/Example.cpp
