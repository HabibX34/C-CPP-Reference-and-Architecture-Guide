//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.26] epoll_wait
//! ============================================================================
/// Index category: Linux Readiness
/// Header / Library: <sys/epoll.h> · Linux

//! Signature / Prototype
/// int epoll_wait(int epfd, struct epoll_event* events, int maxevents, int timeout);

//! Definition and cost
/// Copies ready events out of an epoll instance. A returned event can outlive a logical
/// registration if application state races.

//! Parameters, return value and failure states
/// Pass writable event storage, a positive maximum and millisecond timeout. Track generation or
/// ownership for reused identifiers.
/// Returns the count, 0 for timeout, or -1 with errno.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_26
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.26-epoll-wait/Example.cpp
