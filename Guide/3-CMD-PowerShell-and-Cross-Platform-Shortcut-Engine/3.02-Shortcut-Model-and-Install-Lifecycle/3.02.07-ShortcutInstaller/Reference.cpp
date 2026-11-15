//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.02.07] ShortcutInstaller
//! ============================================================================
/// Index category: Preview Install and Recovery
/// Header / Library: main.cpp · guide C++20 configuration and transaction

//! Signature / Prototype
/// struct ShortcutInstaller;

//! Definition and cost
/// Stages a proposed startup file in the same directory, holds a cooperative lock and publishes
/// it after comparing the expected old bytes.

//! Parameters, return value and failure states
/// Provide a trusted path and desired bytes. Preview the delta and keep receipts scoped to the
/// file this operation owns.
/// Returns a receipt after publish or throws. Competing changes detected before publication cause
/// a conflict.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_02_07
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.02-Shortcut-Model-and-Install-Lifecycle/3.02.07-ShortcutInstaller/Example.cpp
