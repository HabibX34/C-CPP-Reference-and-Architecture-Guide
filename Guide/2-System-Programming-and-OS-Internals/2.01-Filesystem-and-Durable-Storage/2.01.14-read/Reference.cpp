//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.14] read
//! ============================================================================
/// Index category: POSIX File Descriptors
/// Header / Library: <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc

//! Signature / Prototype
/// ssize_t read(int fildes, void* buf, size_t nbyte);

//! Definition and cost
/// Reads into caller-owned storage and advances a seekable file's shared offset. Short reads are
/// valid.

//! Parameters, return value and failure states
/// Provide a valid descriptor and writable buffer. Retry EINTR only as part of a controlled
/// operation.
/// Positive bytes read, 0 for EOF on ordinary files, or -1 with errno. Nonblocking descriptors
/// can report EAGAIN.

//! Platform and build
/// Linux and macOS · local filesystem
/// From the repository root: cmake --build build --target guide_2_01_14
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.14-read/Example.cpp
