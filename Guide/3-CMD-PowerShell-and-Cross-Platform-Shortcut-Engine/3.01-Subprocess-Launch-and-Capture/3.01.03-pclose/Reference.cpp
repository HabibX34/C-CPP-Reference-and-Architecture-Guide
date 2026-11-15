//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.03] _pclose
//! ============================================================================
/// Index category: CRT Shell Pipe
/// Header / Library: <cstdio> / <stdio.h> · UCRT or POSIX libc as indicated

//! Signature / Prototype
/// int __cdecl _pclose(FILE* stream);

//! Definition and cost
/// Closes the CRT pipe stream and waits for the command processor associated with it.

//! Parameters, return value and failure states
/// Pass the stream obtained from _popen or _wpopen exactly once. Drain or finish writing the
/// stream before closing.
/// Returns the termination status or -1 on failure. This call can block until the child exits.

//! Platform and build
/// Windows console, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_01_03
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.03-pclose/Example.cpp
