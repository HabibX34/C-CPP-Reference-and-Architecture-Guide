//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.27] kqueue
//! ============================================================================
/// Index category: macOS Readiness
/// Header / Library: <sys/event.h> · macOS and BSD

//! Signature / Prototype
/// int kqueue(void);

//! Definition and cost
/// Creates a kernel event queue descriptor. Filters represent readiness and other event sources.

//! Parameters, return value and failure states
/// Takes no arguments. Set close-on-exec if the descriptor must stay private to the process.
/// Returns a descriptor or -1 with errno.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_27
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.27-kqueue/Example.cpp
