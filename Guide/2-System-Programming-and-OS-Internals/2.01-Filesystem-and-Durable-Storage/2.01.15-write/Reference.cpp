//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.15] write
//! ============================================================================
/// Index category: POSIX File Descriptors
/// Header / Library: <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc

//! Signature / Prototype
/// ssize_t write(int fildes, const void* buf, size_t nbyte);

//! Definition and cost
/// Transfers bytes from the caller and advances the open description's offset as applicable.
/// Pipes can exert backpressure.

//! Parameters, return value and failure states
/// Pass a bounded readable range. Handle short writes and account for SIGPIPE or EPIPE on a
/// closed pipe.
/// Returns transferred bytes or -1 with errno. A positive partial result must be retained when
/// retrying.

//! Platform and build
/// Linux and macOS · local filesystem
/// From the repository root: cmake --build build --target guide_2_01_15
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.15-write/Example.cpp
