//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.04.04] RegCreateKeyExW
//! ============================================================================
/// Index category: Registry Open and Query
/// Header / Library: <windows.h> · Advapi32.lib

//! Signature / Prototype
/// LSTATUS WINAPI RegCreateKeyExW(HKEY key, LPCWSTR subkey, DWORD reserved, LPWSTR cls, DWORD options, REGSAM access, const LPSECURITY_ATTRIBUTES security, PHKEY result, LPDWORD disposition);

//! Definition and cost
/// Opens or creates a registry key with requested access. The disposition can distinguish newly
/// created and existing keys.

//! Parameters, return value and failure states
/// Pass HKCU and the exact Command Processor subkey for a current-user install. Request only
/// necessary read and write access.
/// Returns ERROR_SUCCESS or a direct Win32 status. Close the returned HKEY with RegCloseKey.

//! Platform and build
/// Windows · interactive CMD
/// From the repository root: cmake --build build --target guide_3_04_04
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.04-CMD-AutoRun-and-DOSKEY/3.04.04-RegCreateKeyExW/Example.cpp
