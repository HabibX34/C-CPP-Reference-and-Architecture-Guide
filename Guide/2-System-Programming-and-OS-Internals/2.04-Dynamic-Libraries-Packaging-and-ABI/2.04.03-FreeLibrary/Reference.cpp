//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.04.03] FreeLibrary
//! ============================================================================
/// Index category: Windows DLL Loading
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI FreeLibrary(HMODULE module);

//! Definition and cost
/// Decrements the loader reference count and can unload the module.

//! Parameters, return value and failure states
/// Release after destroying plugin objects and quiescing callbacks. Release only a load reference
/// this code owns.
/// Returns BOOL. Addresses from the module become invalid when it unloads.

//! Platform and build
/// Windows, Linux and macOS · matching architecture
/// From the repository root: cmake --build build --target guide_2_04_03
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.04-Dynamic-Libraries-Packaging-and-ABI/2.04.03-FreeLibrary/Example.cpp
