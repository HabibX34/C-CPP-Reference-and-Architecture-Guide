//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.02.06] ShellMacroAction
//! ============================================================================
/// Index category: Navigation and Macros
/// Header / Library: main.cpp · guide C++20 configuration and transaction

//! Signature / Prototype
/// struct ShellMacroAction;

//! Definition and cost
/// Represents deliberately authored shell source with a named dialect. This is an executable
/// configuration trust boundary.

//! Parameters, return value and failure states
/// Accept it only from an explicit local authoring path. Keep user-supplied values separate from
/// raw macro text.
/// A dialect mismatch or denied trust decision prevents rendering. Shell syntax validation cannot
/// establish the script's intent.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_02_06
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.02-Shortcut-Model-and-Install-Lifecycle/3.02.06-ShellMacroAction/Example.cpp
