//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.15] recv
//! ============================================================================
/// Index category: Local Sockets
/// Header / Library: <sys/socket.h> and <sys/un.h> · POSIX sockets

//! Signature / Prototype
/// ssize_t recv(int socket, void* buffer, size_t length, int flags);

//! Definition and cost
/// Receives bytes or a datagram depending on the socket type. Stream reads can return part of a
/// frame.

//! Parameters, return value and failure states
/// Pass writable storage and flags. Reconstruct message boundaries explicitly on streams.
/// Returns bytes, 0 for orderly stream shutdown with a positive request size, or -1 with errno.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_15
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.15-recv/Example.cpp
