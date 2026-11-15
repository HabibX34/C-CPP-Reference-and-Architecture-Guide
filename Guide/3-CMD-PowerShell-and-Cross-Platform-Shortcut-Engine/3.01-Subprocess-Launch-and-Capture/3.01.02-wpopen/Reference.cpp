//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.02] _wpopen
//! ============================================================================
/// Index category: CRT Shell Pipe
/// Header / Library: <cstdio> / <stdio.h> · UCRT or POSIX libc as indicated

//! Signature / Prototype
/// FILE* __cdecl _wpopen(const wchar_t* command, const wchar_t* mode);

//! Definition and cost
/// Provides the wide Windows CRT command and mode entry point. Its stream still transfers data
/// according to its selected text or binary mode.

//! Parameters, return value and failure states
/// Pass wide null-terminated strings. Treat shell text as code and keep the arguments fixed or
/// separately validated.
/// Returns a stream or null. Close it with _pclose.

//! Platform and build
/// Windows console, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_01_02
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.02-wpopen/Example.cpp
