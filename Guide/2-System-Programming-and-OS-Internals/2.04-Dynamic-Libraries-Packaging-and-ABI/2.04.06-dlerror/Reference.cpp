//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.04.06] dlerror
//! ============================================================================
/// Index category: POSIX Library Loading
/// Header / Library: <dlfcn.h> · Linux -ldl where required, macOS libSystem

//! Signature / Prototype
/// char* dlerror(void);

//! Definition and cost
/// Obtains and clears the pending dynamic-loader error diagnostic. Later calls can invalidate its
/// storage.

//! Parameters, return value and failure states
/// Call after the loader operation or before dlsym to clear stale state. Copy the text if storing
/// it.
/// Returns a borrowed message or null when there is no pending error.

//! Platform and build
/// Windows, Linux and macOS · matching architecture
/// From the repository root: cmake --build build --target guide_2_04_06
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.04-Dynamic-Libraries-Packaging-and-ABI/2.04.06-dlerror/Example.cpp
