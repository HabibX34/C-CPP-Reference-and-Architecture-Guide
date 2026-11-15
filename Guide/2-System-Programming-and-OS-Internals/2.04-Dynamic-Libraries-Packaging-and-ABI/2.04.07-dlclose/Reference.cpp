//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.04.07] dlclose
//! ============================================================================
/// Index category: POSIX Library Loading
/// Header / Library: <dlfcn.h> · Linux -ldl where required, macOS libSystem

//! Signature / Prototype
/// int dlclose(void* handle);

//! Definition and cost
/// Releases a dynamic-loader reference. Unloading is contingent on remaining references and
/// implementation behavior.

//! Parameters, return value and failure states
/// Use the handle after all plugin-owned objects and code references have been released.
/// Returns 0 or nonzero on failure. Treat resolved addresses as unusable after releasing your
/// load reference.

//! Platform and build
/// Windows, Linux and macOS · matching architecture
/// From the repository root: cmake --build build --target guide_2_04_07
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.04-Dynamic-Libraries-Packaging-and-ABI/2.04.07-dlclose/Example.cpp
