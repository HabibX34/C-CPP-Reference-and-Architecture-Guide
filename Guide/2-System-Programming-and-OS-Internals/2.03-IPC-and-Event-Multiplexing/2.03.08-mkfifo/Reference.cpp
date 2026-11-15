//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.08] mkfifo
//! ============================================================================
/// Index category: Named Pipes
/// Header / Library: <sys/stat.h> · POSIX libc

//! Signature / Prototype
/// int mkfifo(const char* path, mode_t mode);

//! Definition and cost
/// Creates a named FIFO filesystem entry. Byte transfer happens through descriptors opened
/// afterward.

//! Parameters, return value and failure states
/// Pass the pathname and permission bits subject to umask. Opening one end can wait for its peer.
/// Returns 0 or -1 with errno. Remove the filesystem entry when the service owns its lifetime.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_08
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.08-mkfifo/Example.cpp
