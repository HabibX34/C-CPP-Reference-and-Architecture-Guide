//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.03] pipe
//! ============================================================================
/// Index category: Anonymous Pipes
/// Header / Library: <unistd.h>, <fcntl.h> · POSIX libc

//! Signature / Prototype
/// int pipe(int fildes[2]);

//! Definition and cost
/// Creates a byte stream with read and write descriptors. EOF becomes observable when all write
/// descriptors are closed.

//! Parameters, return value and failure states
/// Provide a two-int array. Configure close-on-exec before any concurrent spawn, or use a
/// platform atomic acquisition API where available.
/// Returns 0 or -1 with errno. The array contains read then write descriptors on success.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_03
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.03-pipe/Example.cpp
