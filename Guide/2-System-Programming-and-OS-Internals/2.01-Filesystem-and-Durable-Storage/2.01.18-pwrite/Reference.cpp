//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.18] pwrite
//! ============================================================================
/// Index category: POSIX Positioned I/O and Metadata
/// Header / Library: <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc

//! Signature / Prototype
/// ssize_t pwrite(int fildes, const void* buf, size_t nbyte, off_t offset);

//! Definition and cost
/// Writes at a specified offset while leaving the shared seek position alone. Linux O_APPEND can
/// override the expected offset behavior.

//! Parameters, return value and failure states
/// Use a seekable writable descriptor without O_APPEND for positional writes. Validate offset
/// arithmetic.
/// Returns the written count or -1 with errno. Handle a partial transfer.

//! Platform and build
/// Linux and macOS · local filesystem
/// From the repository root: cmake --build build --target guide_2_01_18
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.18-pwrite/Example.cpp
