//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.28] kevent
//! ============================================================================
/// Index category: macOS Readiness
/// Header / Library: <sys/event.h> · macOS and BSD

//! Signature / Prototype
/// int kevent(int kq, const struct kevent* changes, int nchanges, struct kevent* events, int nevents, const struct timespec* timeout);

//! Definition and cost
/// Applies registration changes and retrieves available events. Filter-specific data and EV_ERROR
/// can report per-change outcomes.

//! Parameters, return value and failure states
/// Pass arrays with correct counts and optional timeout. Keep udata valid or use stable IDs.
/// Returns the event count, 0 for timeout, or -1 with errno. Inspect EV_ERROR in returned events.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_28
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.28-kevent/Example.cpp
