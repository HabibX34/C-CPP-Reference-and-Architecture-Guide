//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.04.08] PluginApiV1
//! ============================================================================
/// Index category: Plugin ABI and Search Paths
/// Header / Library: plugin_api.h · guide C ABI

//! Signature / Prototype
/// typedef struct PluginApiV1 PluginApiV1;

//! Definition and cost
/// A size-and-version-prefixed table of C-callable function pointers. The host checks the
/// supported prefix before reading callbacks.

//! Parameters, return value and failure states
/// Export one version-negotiation symbol. Define the calling convention and allocator ownership
/// in the shared header.
/// Reject incompatible major versions or undersized tables. Keep reserved fields available for
/// additive changes.

//! Platform and build
/// Windows, Linux and macOS · matching architecture
/// From the repository root: cmake --build build --target guide_2_04_08
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.04-Dynamic-Libraries-Packaging-and-ABI/2.04.08-PluginApiV1/Example.cpp
