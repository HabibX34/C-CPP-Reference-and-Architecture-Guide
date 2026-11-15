//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.17] ProcessResult
//! ============================================================================
/// Index category: Asynchronous Orchestration
/// Header / Library: main.cpp · guide C++20 runner on Win32

//! Signature / Prototype
/// struct ProcessResult;

//! Definition and cost
/// Owns exit status, termination reason and bounded stdout and stderr captured by dedicated
/// drainers.

//! Parameters, return value and failure states
/// Read the result only after the asynchronous operation finishes. Treat truncated output as an
/// explicit state.
/// A timeout remains distinguishable from a nonzero child exit. Startup and I/O failures can
/// propagate separately.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_3_01_17
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.17-ProcessResult/Example.cpp
