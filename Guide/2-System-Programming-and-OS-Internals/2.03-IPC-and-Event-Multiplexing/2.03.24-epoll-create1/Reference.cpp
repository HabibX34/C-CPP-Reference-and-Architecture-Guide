//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.24] epoll_create1
//! ============================================================================
/// Index category: Linux Readiness
/// Header / Library: <sys/epoll.h> · Linux

//! Signature / Prototype
/// int epoll_create1(int flags);

//! Definition and cost
/// Creates an epoll instance whose interest list persists across waits.

//! Parameters, return value and failure states
/// Use EPOLL_CLOEXEC for an event descriptor that should not survive exec.
/// Returns a descriptor or -1 with errno.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_24
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.24-epoll-create1/Example.cpp
