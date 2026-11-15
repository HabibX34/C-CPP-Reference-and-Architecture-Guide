//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.04.01] LoadLibraryExW
//! ============================================================================
/// Index category: Windows DLL Loading
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// HMODULE WINAPI LoadLibraryExW(LPCWSTR name, HANDLE file, DWORD flags);

//! Definition and cost
/// Loads a module and its dependencies under the specified loader policy. Initialization can run
/// during load.

//! Parameters, return value and failure states
/// Use an absolute trusted path, null reserved file handle and controlled dependency-search
/// flags.
/// Returns a module handle or null. Hold the module while code or objects from it are reachable.

//! Platform and build
/// Windows, Linux and macOS · matching architecture
/// From the repository root: cmake --build build --target guide_2_04_01
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.04-Dynamic-Libraries-Packaging-and-ABI/2.04.01-LoadLibraryExW/Example.cpp
