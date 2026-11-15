//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.01] _popen
//! ============================================================================
/// Index category: CRT Shell Pipe
/// Header / Library: <cstdio> / <stdio.h> · UCRT or POSIX libc as indicated

//! Signature / Prototype
/// FILE* __cdecl _popen(const char* command, const char* mode);

//! Definition and cost
/// Runs a command through the CRT command processor and returns one direction of a pipe. Opening,
/// reading and close/wait can block.

//! Parameters, return value and failure states
/// Pass a trusted command string and a mode such as r or w. Run the blocking operation on a
/// worker when a console caller needs asynchronous control.
/// Returns a FILE* or null. The Microsoft CRT documents GUI subsystem restrictions. Use direct
/// process creation for GUI capture.

//! Platform and build
/// Windows console, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_01_01
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.01-popen/Example.cpp
