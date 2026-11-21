//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.25] epoll_ctl
//! ============================================================================
/// Index category: Linux Readiness
/// Header / Library: <sys/epoll.h> · Linux

//! Signature / Prototype
/// int epoll_ctl(int epfd, int op, int fd, struct epoll_event* event);

//! Definition and cost
/// Adds, modifies or deletes an interest. User data identifies the registration when readiness is
/// reported.

//! Parameters, return value and failure states
/// Pass an epoll descriptor, operation, target descriptor and event data where required. Choose
/// level or edge behavior intentionally.
/// Returns 0 or -1 with errno. Edge-triggered use needs nonblocking drain and rearm rules.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_25
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.25-epoll-ctl/Example.cpp
