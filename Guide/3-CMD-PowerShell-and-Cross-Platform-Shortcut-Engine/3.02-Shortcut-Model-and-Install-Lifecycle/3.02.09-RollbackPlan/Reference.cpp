//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.02.09] RollbackPlan
//! ============================================================================
/// Index category: Preview Install and Recovery
/// Header / Library: main.cpp · guide C++20 configuration and transaction

//! Signature / Prototype
/// struct RollbackPlan;

//! Definition and cost
/// Restores saved content or removes an originally absent file only when the current content
/// still equals the installation result.

//! Parameters, return value and failure states
/// Pass the receipt under the same lock policy. Account for profile edits by the user after
/// installation.
/// Returns after restore or raises a conflict. Avoid deleting or overwriting a changed file.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_02_09
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.02-Shortcut-Model-and-Install-Lifecycle/3.02.09-RollbackPlan/Example.cpp
