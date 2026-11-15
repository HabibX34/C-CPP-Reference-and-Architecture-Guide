//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.20] fstat
//! ============================================================================
/// Index category: POSIX Positioned I/O and Metadata
/// Header / Library: <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc

//! Signature / Prototype
/// int fstat(int fildes, struct stat* buf);

//! Definition and cost
/// Reads metadata from the opened object, avoiding a second path lookup.

//! Parameters, return value and failure states
/// Pass the open descriptor and writable stat storage. Use S_ISREG before accepting a
/// regular-file-only input.
/// Returns 0 or -1 with errno. The metadata can change after the call.

//! Platform and build
/// Linux and macOS · local filesystem
/// From the repository root: cmake --build build --target guide_2_01_20
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.20-fstat/Example.cpp
