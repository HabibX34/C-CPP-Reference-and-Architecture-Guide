//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.19] lseek
//! ============================================================================
/// Index category: POSIX Positioned I/O and Metadata
/// Header / Library: <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc

//! Signature / Prototype
/// off_t lseek(int fildes, off_t offset, int whence);

//! Definition and cost
/// Changes the file offset associated with the open description. Duplicated descriptors can
/// observe the same position.

//! Parameters, return value and failure states
/// Supply an offset and SEEK_SET, SEEK_CUR or SEEK_END as applicable. Pipes do not support
/// seeking.
/// Returns the resulting offset or off_t(-1) with errno. Seeking beyond EOF can precede sparse
/// writes.

//! Platform and build
/// Linux and macOS · local filesystem
/// From the repository root: cmake --build build --target guide_2_01_19
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.19-lseek/Example.cpp
