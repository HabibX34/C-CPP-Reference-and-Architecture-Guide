//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.05] fcntl
//! ============================================================================
/// Index category: Anonymous Pipes
/// Header / Library: <unistd.h>, <fcntl.h> · POSIX libc

//! Signature / Prototype
/// int fcntl(int fildes, int cmd, ...);

//! Definition and cost
/// Queries or changes descriptor flags, file-status flags, locks or duplicated descriptors
/// depending on the command.

//! Parameters, return value and failure states
/// Supply the command-specific argument type. F_SETFD changes descriptor flags. F_SETFL changes
/// status flags on the open description.
/// Return type is int, with command-specific successful values and -1 with errno on failure.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_05
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.05-fcntl/Example.cpp
