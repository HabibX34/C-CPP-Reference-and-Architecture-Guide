//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.20] ProcessGroupPolicy
//! ============================================================================
/// Index category: Process Supervision
/// Header / Library: <spawn.h>, <signal.h> · guide implementation

//! Signature / Prototype
/// struct ProcessGroupPolicy;

//! Definition and cost
/// Creates a child-owned process group before execution so shutdown can address related processes
/// by group. Descendants can deliberately leave the group.

//! Parameters, return value and failure states
/// Supply the spawn attributes and retain the child identity until reaped. Signal only a
/// positively identified group.
/// Returns a configured attribute object or throws on an OS error. Reap the leader even after
/// cancellation.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_2_02_20
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.20-ProcessGroupPolicy/Example.cpp
