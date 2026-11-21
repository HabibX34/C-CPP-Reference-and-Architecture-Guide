//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.06] CreateProcessW
//! ============================================================================
/// Index category: Win32 Launch and Handle Whitelist
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI CreateProcessW(LPCWSTR app, LPWSTR commandLine, LPSECURITY_ATTRIBUTES processAttributes, LPSECURITY_ATTRIBUTES threadAttributes, BOOL inherit, DWORD flags, LPVOID environment, LPCWSTR cwd, LPSTARTUPINFOW startup, LPPROCESS_INFORMATION process);

//! Definition and cost
/// Launches the chosen program with redirected standard handles and a constrained
/// inherited-handle set in this runner.

//! Parameters, return value and failure states
/// Use EXTENDED_STARTUPINFO_PRESENT, TRUE for inherit and a writable CRT-encoded command line.
/// Start suspended when assigning a Job before execution.
/// Returns BOOL. Successful launch returns distinct process and thread handles. Exit status and
/// captured output are separate results.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_3_01_06
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.06-CreateProcessW/Example.cpp
