//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.02.01] ShortcutDefinition
//! ============================================================================
/// Index category: Validated Definitions
/// Header / Library: main.cpp · guide C++20 configuration and transaction

//! Signature / Prototype
/// struct ShortcutDefinition;

//! Definition and cost
/// Combines a validated name with one typed action. Action type determines whether the shell
/// itself must change location or can run a child process.

//! Parameters, return value and failure states
/// Supply a declared name and NavigateAction, RunProgramAction or ShellMacroAction.
/// A definition enters the registry only after validation. Raw macro source needs explicit
/// trusted authoring.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_02_01
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.02-Shortcut-Model-and-Install-Lifecycle/3.02.01-ShortcutDefinition/Example.cpp
