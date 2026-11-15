//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.04] popen
//! ============================================================================
/// Index category: CRT Shell Pipe
/// Header / Library: <cstdio> / <stdio.h> · UCRT or POSIX libc as indicated

//! Signature / Prototype
/// FILE* popen(const char* command, const char* mode);

//! Definition and cost
/// Starts a POSIX shell command and exposes one direction of its standard stream. The command
/// string is shell syntax.

//! Parameters, return value and failure states
/// Supply trusted shell text and portable r or w mode. Serialize around inherited-descriptor
/// policy as appropriate.
/// Returns a stream or null with errno. Dispose of it through pclose.

//! Platform and build
/// Windows console, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_01_04
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.04-popen/Example.cpp
