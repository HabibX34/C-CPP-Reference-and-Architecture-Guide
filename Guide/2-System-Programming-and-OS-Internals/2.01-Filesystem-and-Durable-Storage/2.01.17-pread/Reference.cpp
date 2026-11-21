//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.17] pread
//! ============================================================================
/// Index category: POSIX Positioned I/O and Metadata
/// Header / Library: <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc

//! Signature / Prototype
/// ssize_t pread(int fildes, void* buf, size_t nbyte, off_t offset);

//! Definition and cost
/// Reads at a specified offset without changing the shared seek position.

//! Parameters, return value and failure states
/// Pass a seekable descriptor, writable region, bounded byte count and valid offset.
/// Returns bytes, 0 at EOF, or -1 with errno. Handle short reads.

//! Platform and build
/// Linux and macOS · local filesystem
/// From the repository root: cmake --build build --target guide_2_01_17
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.17-pread/Example.cpp
