//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.04.09] OpaqueHandleABI
//! ============================================================================
/// Index category: Plugin ABI and Search Paths
/// Header / Library: plugin_api.h · guide C ABI

//! Signature / Prototype
/// typedef void* OpaqueHandleABI;

//! Definition and cost
/// An opaque token hides plugin-private representation. Memory is allocated and released by the
/// plugin that owns it.

//! Parameters, return value and failure states
/// Return a token only on successful creation. Pass it to compatible plugin operations and
/// destroy exactly once.
/// Null denotes acquisition failure in this example. The host does not dereference or free the
/// token.

//! Platform and build
/// Windows, Linux and macOS · matching architecture
/// From the repository root: cmake --build build --target guide_2_04_09
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.04-Dynamic-Libraries-Packaging-and-ABI/2.04.09-OpaqueHandleABI/Example.cpp
