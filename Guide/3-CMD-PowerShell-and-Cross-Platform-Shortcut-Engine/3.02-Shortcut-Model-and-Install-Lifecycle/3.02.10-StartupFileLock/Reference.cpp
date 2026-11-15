//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.02.10] StartupFileLock
//! ============================================================================
/// Index category: Preview Install and Recovery
/// Header / Library: main.cpp · guide C++20 configuration and transaction

//! Signature / Prototype
/// class StartupFileLock;

//! Definition and cost
/// Uses atomic directory creation as a portable cooperative lock. It coordinates instances
/// following the same convention.

//! Parameters, return value and failure states
/// Use a sibling lock path in a private parent. Handle an existing lock as busy. Recover stale
/// locks only after establishing ownership.
/// Acquisition succeeds or throws. Scope exit removes only the owned empty lock directory.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_02_10
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.02-Shortcut-Model-and-Install-Lifecycle/3.02.10-StartupFileLock/Example.cpp
