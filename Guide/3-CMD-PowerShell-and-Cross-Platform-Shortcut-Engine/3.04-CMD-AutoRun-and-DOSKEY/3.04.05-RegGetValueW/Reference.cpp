//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.04.05] RegGetValueW
//! ============================================================================
/// Index category: Registry Open and Query
/// Header / Library: <windows.h> · Advapi32.lib

//! Signature / Prototype
/// LSTATUS WINAPI RegGetValueW(HKEY key, LPCWSTR subkey, LPCWSTR value, DWORD flags, LPDWORD type, PVOID data, LPDWORD size);

//! Definition and cost
/// Reads a registry value with optional type filtering. A null data pointer can query the byte
/// count before reading.

//! Parameters, return value and failure states
/// Pass type flags and RRF_NOEXPAND when preserving the raw stored data. Repeat or fail safely if
/// the value changes during sizing.
/// Returns a direct status and fills requested outputs on success. ERROR_FILE_NOT_FOUND
/// represents absence.

//! Platform and build
/// Windows · interactive CMD
/// From the repository root: cmake --build build --target guide_3_04_05
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.04-CMD-AutoRun-and-DOSKEY/3.04.05-RegGetValueW/Example.cpp
