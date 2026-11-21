//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.03.02] $PROFILE.CurrentUserAllHosts
//! ============================================================================
/// Index category: Profile Discovery
/// Header / Library: install.ps1 · Windows PowerShell 5.1 or PowerShell 7

//! Signature / Prototype
/// $PROFILE.CurrentUserAllHosts

//! Definition and cost
/// Selects the current user's profile shared across hosts of that PowerShell installation.

//! Parameters, return value and failure states
/// Read it from the actual target host. Choose it when all hosts in that edition should load the
/// function.
/// Returns a path. It does not automatically cross from Windows PowerShell to PowerShell 7.

//! Platform and build
/// Windows PowerShell 5.1 and PowerShell 7 on Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_03_02
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.02-PROFILE-CurrentUserAllHosts/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.02-PROFILE-CurrentUserAllHosts/Example.ps1
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
