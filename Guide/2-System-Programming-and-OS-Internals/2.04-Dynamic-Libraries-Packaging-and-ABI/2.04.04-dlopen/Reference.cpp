//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.04.04] dlopen
//! ============================================================================
/// Index category: POSIX Library Loading
/// Header / Library: <dlfcn.h> · Linux -ldl where required, macOS libSystem

//! Signature / Prototype
/// void* dlopen(const char* file, int mode);

//! Definition and cost
/// Loads a shared object into the process under the selected resolution and visibility policy.
/// Initializers can execute.

//! Parameters, return value and failure states
/// Use an absolute trusted path with RTLD_NOW and RTLD_LOCAL for this example. Package
/// dependencies deliberately.
/// Returns a loader handle or null. Read dlerror for the diagnostic.

//! Platform and build
/// Windows, Linux and macOS · matching architecture
/// From the repository root: cmake --build build --target guide_2_04_04
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.04-Dynamic-Libraries-Packaging-and-ABI/2.04.04-dlopen/Example.cpp
