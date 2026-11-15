//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.13] openat
//! ============================================================================
/// Index category: POSIX File Descriptors
/// Header / Library: <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc

//! Signature / Prototype
/// int openat(int fd, const char* path, int oflag, ...);

//! Definition and cost
/// Resolves a relative pathname against a directory descriptor. A trusted directory handle stays
/// bound to the opened object across renames.

//! Parameters, return value and failure states
/// Supply a directory descriptor, relative path, flags and a mode for creation. Enforce component
/// and symlink policy separately.
/// Returns a descriptor or -1 with errno. Absolute paths bypass the supplied directory
/// descriptor.

//! Platform and build
/// Linux and macOS · local filesystem
/// From the repository root: cmake --build build --target guide_2_01_13
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.13-openat/Example.cpp
