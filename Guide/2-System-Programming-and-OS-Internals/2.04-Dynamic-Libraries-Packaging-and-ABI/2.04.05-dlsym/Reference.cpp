//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.04.05] dlsym
//! ============================================================================
/// Index category: POSIX Library Loading
/// Header / Library: <dlfcn.h> · Linux -ldl where required, macOS libSystem

//! Signature / Prototype
/// void* dlsym(void* handle, const char* name);

//! Definition and cost
/// Resolves a symbol in the loader's lookup scope. Its address can be null without reporting a
/// lookup error in some cases.

//! Parameters, return value and failure states
/// Clear dlerror, call dlsym with the exact exported name, then read dlerror. Use the POSIX
/// function pointer conversion supported on this target.
/// Returns a symbol address. A nonnull dlerror string indicates failure.

//! Platform and build
/// Windows, Linux and macOS · matching architecture
/// From the repository root: cmake --build build --target guide_2_04_05
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.04-Dynamic-Libraries-Packaging-and-ABI/2.04.05-dlsym/Example.cpp
