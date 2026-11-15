//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.04.02] GetProcAddress
//! ============================================================================
/// Index category: Windows DLL Loading
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// FARPROC WINAPI GetProcAddress(HMODULE module, LPCSTR name);

//! Definition and cost
/// Resolves a module export by exact narrow name or documented ordinal.

//! Parameters, return value and failure states
/// Use an owned loaded module and a known ABI symbol. Match the calling convention and full
/// function type.
/// Returns the address or null. A wrong cast can corrupt the call boundary.

//! Platform and build
/// Windows, Linux and macOS · matching architecture
/// From the repository root: cmake --build build --target guide_2_04_02
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.04-Dynamic-Libraries-Packaging-and-ABI/2.04.02-GetProcAddress/Example.cpp
