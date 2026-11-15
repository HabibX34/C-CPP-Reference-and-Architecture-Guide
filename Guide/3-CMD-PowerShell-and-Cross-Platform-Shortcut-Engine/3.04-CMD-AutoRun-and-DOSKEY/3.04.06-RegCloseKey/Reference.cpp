//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.04.06] RegCloseKey
//! ============================================================================
/// Index category: Registry Open and Query
/// Header / Library: <windows.h> · Advapi32.lib

//! Signature / Prototype
/// LSTATUS WINAPI RegCloseKey(HKEY hKey);

//! Definition and cost
/// Releases the opened registry key reference. Predefined roots are handled under the registry
/// API's rules.

//! Parameters, return value and failure states
/// Pass the key handle this code opened. Use it before process shutdown and after pending
/// operations.
/// Returns ERROR_SUCCESS or a direct error value.

//! Platform and build
/// Windows · interactive CMD
/// From the repository root: cmake --build build --target guide_3_04_06
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.04-CMD-AutoRun-and-DOSKEY/3.04.06-RegCloseKey/Example.cpp
