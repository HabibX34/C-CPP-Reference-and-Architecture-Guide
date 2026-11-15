//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.13] connect
//! ============================================================================
/// Index category: Local Sockets
/// Header / Library: <sys/socket.h> and <sys/un.h> · POSIX sockets

//! Signature / Prototype
/// int connect(int socket, const struct sockaddr* address, socklen_t address_len);

//! Definition and cost
/// Initiates a connection to the supplied address. A nonblocking connection can finish
/// asynchronously.

//! Parameters, return value and failure states
/// Supply a compatible socket and address. For pending completion, check SO_ERROR after
/// readiness.
/// Returns 0 or -1 with errno. EINPROGRESS indicates a nonblocking attempt is pending.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_13
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.13-connect/Example.cpp
