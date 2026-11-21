//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.23] PosixArgvPolicy
//! ============================================================================
/// Index category: Shell Choice and Quoting
/// Header / Library: main.cpp · guide C++20 POSIX implementation

//! Signature / Prototype
/// struct PosixArgvPolicy;

//! Definition and cost
/// Builds the mutable pointer array accepted by posix_spawn from owned string arguments. Direct
/// invocation bypasses shell interpretation.

//! Parameters, return value and failure states
/// Provide a nonempty argv array with no embedded nulls. Keep strings alive and unmoved until
/// spawn returns.
/// Produces the required null-terminated char* array or rejects invalid input.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_3_01_23
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.23-PosixArgvPolicy/Example.cpp
