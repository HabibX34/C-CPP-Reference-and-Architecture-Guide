//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.05] pclose
//! ============================================================================
/// Index category: CRT Shell Pipe
/// Header / Library: <cstdio> / <stdio.h> · UCRT or POSIX libc as indicated

//! Signature / Prototype
/// int pclose(FILE* stream);

//! Definition and cost
/// Closes the pipe and waits for the associated command processor.

//! Parameters, return value and failure states
/// Pass one popen-owned stream. A completed read and command success are separate facts.
/// Returns a wait status or -1 with errno. Decode it with WIFEXITED and WEXITSTATUS where
/// applicable.

//! Platform and build
/// Windows console, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_01_05
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.05-pclose/Example.cpp
