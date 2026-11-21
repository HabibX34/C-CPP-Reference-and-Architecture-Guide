//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.09] socket
//! ============================================================================
/// Index category: Local Sockets
/// Header / Library: <sys/socket.h> and <sys/un.h> · POSIX sockets

//! Signature / Prototype
/// int socket(int domain, int type, int protocol);

//! Definition and cost
/// Creates an endpoint with the requested address family and transport semantics.

//! Parameters, return value and failure states
/// Use AF_UNIX and SOCK_STREAM for the local example. Select close-on-exec and blocking policy
/// before sharing.
/// Returns a descriptor or -1 with errno.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_09
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.09-socket/Example.cpp
