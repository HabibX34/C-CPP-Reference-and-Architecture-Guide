//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.09] fsync
//! ============================================================================
/// Index category: Atomic Replacement
/// Header / Library: <unistd.h>, <fcntl.h> and <sys/stat.h> · POSIX libc

//! Signature / Prototype
/// int fsync(int fildes);

//! Definition and cost
/// Requests synchronization of file data and relevant metadata to the storage layer. A directory
/// entry can require a separate directory sync where supported.

//! Parameters, return value and failure states
/// Pass a valid descriptor and account for the filesystem's guarantees. macOS can provide a
/// stronger device flush through F_FULLFSYNC where supported.
/// Returns 0 or -1 with errno. A post-rename sync error leaves the visible update potentially
/// committed.

//! Platform and build
/// Linux and macOS · local filesystem
/// From the repository root: cmake --build build --target guide_2_01_09
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.09-fsync/Example.cpp
