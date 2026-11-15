//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.26] SymlinkRaceGuard
//! ============================================================================
/// Index category: Path and Crash-Durability Policy
/// Header / Library: <fcntl.h>, <unistd.h>, <sys/stat.h> · guide implementation

//! Signature / Prototype
/// struct SymlinkRaceGuard;

//! Definition and cost
/// Uses a trusted root descriptor and opens a validated child component without following its
/// final symlink. It inspects the actual opened object.

//! Parameters, return value and failure states
/// Accept a leaf name and flags. Reject separators, dot components and embedded nulls.
/// Intermediate paths need a component-by-component policy.
/// Returns an owning descriptor or raises an OS error. A malicious writer to the trusted
/// directory can still affect names.

//! Platform and build
/// Linux and macOS · local filesystem
/// From the repository root: cmake --build build --target guide_2_01_26
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.26-SymlinkRaceGuard/Example.cpp
