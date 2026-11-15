//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.02.04] NavigateAction
//! ============================================================================
/// Index category: Navigation and Macros
/// Header / Library: main.cpp · guide C++20 configuration and transaction

//! Signature / Prototype
/// struct NavigateAction;

//! Definition and cost
/// Stores a trusted absolute directory. Navigation runs inside the interactive shell so it
/// changes that shell's own working directory.

//! Parameters, return value and failure states
/// Provide an absolute directory path. Quote it as a shell literal when generating source.
/// The generated function reports location errors through the host shell. A child process cannot
/// change the parent's cwd.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_02_04
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.02-Shortcut-Model-and-Install-Lifecycle/3.02.04-NavigateAction/Example.cpp
