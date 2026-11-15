//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.12] accept
//! ============================================================================
/// Index category: Local Sockets
/// Header / Library: <sys/socket.h> and <sys/un.h> · POSIX sockets

//! Signature / Prototype
/// int accept(int socket, struct sockaddr* address, socklen_t* address_len);

//! Definition and cost
/// Removes a pending connection and returns a separate connected descriptor. The listening
/// descriptor remains available.

//! Parameters, return value and failure states
/// Pass optional peer-address outputs or both null. Configure accepted descriptor flags on the
/// target platform.
/// Returns a connected descriptor or -1 with errno. Nonblocking readiness may be stale.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_12
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.12-accept/Example.cpp
