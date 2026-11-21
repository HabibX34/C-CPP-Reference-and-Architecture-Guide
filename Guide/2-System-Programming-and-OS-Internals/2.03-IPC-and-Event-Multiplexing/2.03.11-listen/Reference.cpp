//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.11] listen
//! ============================================================================
/// Index category: Local Sockets
/// Header / Library: <sys/socket.h> and <sys/un.h> · POSIX sockets

//! Signature / Prototype
/// int listen(int socket, int backlog);

//! Definition and cost
/// Makes a connection-oriented socket passive and establishes a backlog hint.

//! Parameters, return value and failure states
/// Pass a bound socket and backlog appropriate to the application. Queue limits depend on the OS.
/// Returns 0 or -1 with errno.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_11
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.11-listen/Example.cpp
