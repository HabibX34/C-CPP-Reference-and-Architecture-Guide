//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.02.05] RunProgramAction
//! ============================================================================
/// Index category: Navigation and Macros
/// Header / Library: main.cpp · guide C++20 configuration and transaction

//! Signature / Prototype
/// struct RunProgramAction;

//! Definition and cost
/// Stores an executable and an argument vector. A process launcher can transmit them without
/// evaluating shell operators.

//! Parameters, return value and failure states
/// Supply a trusted absolute executable and individually validated arguments.
/// Returns the invoked program's exit or launch outcome through the chosen runner.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_02_05
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.02-Shortcut-Model-and-Install-Lifecycle/3.02.05-RunProgramAction/Example.cpp
