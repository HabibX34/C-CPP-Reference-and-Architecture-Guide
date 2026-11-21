//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.20] WindowsArgvEncoder
//! ============================================================================
/// Index category: Shell Choice and Quoting
/// Header / Library: main.cpp · guide C++20 runner on Win32

//! Signature / Prototype
/// struct WindowsArgvEncoder;

//! Definition and cost
/// Encodes one argument for the Microsoft CRT-style parser. Backslashes preceding quotes or the
/// final closing quote are escaped according to that grammar.

//! Parameters, return value and failure states
/// Supply an individual argument, including empty arguments when meaningful. Pass
/// lpApplicationName separately.
/// Returns a quoted argument. It is for compatible argv parsers and does not define CMD or
/// PowerShell grammar.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_3_01_20
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.20-WindowsArgvEncoder/Example.cpp
