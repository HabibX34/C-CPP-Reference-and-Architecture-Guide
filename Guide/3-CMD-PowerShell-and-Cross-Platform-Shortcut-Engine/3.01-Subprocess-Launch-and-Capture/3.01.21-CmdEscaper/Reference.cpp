//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.21] CmdEscaper
//! ============================================================================
/// Index category: Shell Choice and Quoting
/// Header / Library: main.cpp · guide C++20 runner on Win32

//! Signature / Prototype
/// struct CmdEscaper;

//! Definition and cost
/// Constructs an argument sequence for a fixed CMD command. The example uses an allowlisted
/// operation with /d.

//! Parameters, return value and failure states
/// Supply only the trusted operation exposed by the wrapper. Keep arbitrary external data outside
/// shell source.
/// Returns a fixed argv sequence. Shell quoting and variable expansion remain CMD-specific.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_3_01_21
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.21-CmdEscaper/Example.cpp
