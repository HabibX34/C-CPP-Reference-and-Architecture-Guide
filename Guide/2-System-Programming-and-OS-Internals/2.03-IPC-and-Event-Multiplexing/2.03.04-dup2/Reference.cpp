//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.04] dup2
//! ============================================================================
/// Index category: Anonymous Pipes
/// Header / Library: <unistd.h>, <fcntl.h> · POSIX libc

//! Signature / Prototype
/// int dup2(int fildes, int fildes2);

//! Definition and cost
/// Makes a target descriptor reference the same open file description. If needed it closes the
/// target as part of the duplication.

//! Parameters, return value and failure states
/// Pass a valid source and intended target descriptor. Handle the equal-descriptor case and
/// target FD_CLOEXEC policy explicitly.
/// Returns the target descriptor or -1 with errno. Shared file status flags and offsets follow
/// the open description.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_04
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.04-dup2/Example.cpp
