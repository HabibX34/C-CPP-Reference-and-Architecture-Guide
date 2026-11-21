//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.04.08] RegDeleteValueW
//! ============================================================================
/// Index category: Registry Write and Restore
/// Header / Library: <windows.h> · Advapi32.lib

//! Signature / Prototype
/// LSTATUS WINAPI RegDeleteValueW(HKEY key, LPCWSTR name);

//! Definition and cost
/// Removes one value from the opened key. The parent key and unrelated values remain available.

//! Parameters, return value and failure states
/// Pass the owned value name after comparing its live data with the recorded value.
/// Returns a direct status. Absence and access failure are distinguishable.

//! Platform and build
/// Windows · interactive CMD
/// From the repository root: cmake --build build --target guide_3_04_08
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.04-CMD-AutoRun-and-DOSKEY/3.04.08-RegDeleteValueW/Example.cpp
