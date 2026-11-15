//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.04.07] RegSetValueExW
//! ============================================================================
/// Index category: Registry Write and Restore
/// Header / Library: <windows.h> · Advapi32.lib

//! Signature / Prototype
/// LSTATUS WINAPI RegSetValueExW(HKEY key, LPCWSTR name, DWORD reserved, DWORD type, const BYTE* data, DWORD size);

//! Definition and cost
/// Sets a typed registry value. Writing AutoRun changes behavior of later CMD startups under the
/// configured scope.

//! Parameters, return value and failure states
/// Use REG_SZ with the byte count including the terminating wide null. Compare ownership before
/// modifying a preexisting value.
/// Returns a direct status. Re-read to verify the resulting data when an installer must issue a
/// receipt.

//! Platform and build
/// Windows · interactive CMD
/// From the repository root: cmake --build build --target guide_3_04_07
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.04-CMD-AutoRun-and-DOSKEY/3.04.07-RegSetValueExW/Example.cpp
