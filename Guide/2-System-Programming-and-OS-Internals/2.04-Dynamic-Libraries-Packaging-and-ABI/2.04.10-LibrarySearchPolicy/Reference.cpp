//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.04.10] LibrarySearchPolicy
//! ============================================================================
/// Index category: Plugin ABI and Search Paths
/// Header / Library: plugin_api.h · guide C ABI

//! Signature / Prototype
/// struct LibrarySearchPolicy;

//! Definition and cost
/// Validates the host's explicit module pathname and chooses safe loader flags. A deployment
/// policy controls dependency paths separately.

//! Parameters, return value and failure states
/// Provide an absolute path from trusted configuration. On ELF and Mach-O, audit RUNPATH or
/// @rpath and install names.
/// Rejects an invalid path and returns a loadable location or reports a loader failure.

//! Platform and build
/// Windows, Linux and macOS · matching architecture
/// From the repository root: cmake --build build --target guide_2_04_10
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.04-Dynamic-Libraries-Packaging-and-ABI/2.04.10-LibrarySearchPolicy/Example.cpp
