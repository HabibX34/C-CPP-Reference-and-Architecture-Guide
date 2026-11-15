//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.16] close
//! ============================================================================
/// Index category: POSIX File Descriptors
/// Header / Library: <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc

//! Signature / Prototype
/// int close(int fildes);

//! Definition and cost
/// Releases a descriptor number. Other descriptors referencing the same open description can keep
/// it alive.

//! Parameters, return value and failure states
/// Pass one owned descriptor. In a threaded process, coordinate ownership and account for
/// target-specific EINTR close semantics.
/// Returns 0 or -1 with errno. On Linux a failed close generally releases the number. Blind retry
/// can close a reused descriptor.

//! Platform and build
/// Linux and macOS · local filesystem
/// From the repository root: cmake --build build --target guide_2_01_16
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.16-close/Example.cpp
