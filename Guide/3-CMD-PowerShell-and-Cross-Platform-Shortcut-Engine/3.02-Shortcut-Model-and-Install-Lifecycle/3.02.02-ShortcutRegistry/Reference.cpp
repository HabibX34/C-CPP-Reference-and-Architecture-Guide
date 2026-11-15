//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.02.02] ShortcutRegistry
//! ============================================================================
/// Index category: Validated Definitions
/// Header / Library: main.cpp · guide C++20 configuration and transaction

//! Signature / Prototype
/// class ShortcutRegistry;

//! Definition and cost
/// Maintains a deterministic mapping from canonical names to definitions. A duplicate name would
/// shadow or replace an earlier action and is rejected by the example.

//! Parameters, return value and failure states
/// Insert one definition at a time. Decide precedence explicitly when loading layered
/// configuration.
/// Returns stable lookup results until mutation. Duplicate or malformed names are rejected.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_02_02
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.02-Shortcut-Model-and-Install-Lifecycle/3.02.02-ShortcutRegistry/Example.cpp
