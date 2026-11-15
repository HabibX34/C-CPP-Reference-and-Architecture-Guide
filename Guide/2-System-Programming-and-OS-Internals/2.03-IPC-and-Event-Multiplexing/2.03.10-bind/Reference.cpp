//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.10] bind
//! ============================================================================
/// Index category: Local Sockets
/// Header / Library: <sys/socket.h> and <sys/un.h> · POSIX sockets

//! Signature / Prototype
/// int bind(int socket, const struct sockaddr* address, socklen_t address_len);

//! Definition and cost
/// Associates a local address with a socket. A pathname Unix socket creates a directory entry.

//! Parameters, return value and failure states
/// Supply the correct address family, address length and a controlled pathname. Avoid unlinking
/// arbitrary preexisting entries.
/// Returns 0 or -1 with errno, including address-in-use.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_10
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.10-bind/Example.cpp
