//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.14] send
//! ============================================================================
/// Index category: Local Sockets
/// Header / Library: <sys/socket.h> and <sys/un.h> · POSIX sockets

//! Signature / Prototype
/// ssize_t send(int socket, const void* buffer, size_t length, int flags);

//! Definition and cost
/// Writes bytes to a connected socket. A stream does not preserve message boundaries.

//! Parameters, return value and failure states
/// Pass a bounded buffer and flags. On a closed peer, use the platform's SIGPIPE policy and
/// report EPIPE.
/// Returns bytes accepted or -1 with errno. Loop for a complete frame.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_14
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.14-send/Example.cpp
