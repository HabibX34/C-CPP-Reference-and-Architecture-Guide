//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.03.03] $PROFILE.CurrentUserCurrentHost
//! ============================================================================
/// Index category: Profile Discovery
/// Header / Library: install.ps1 · Windows PowerShell 5.1 or PowerShell 7

//! Signature / Prototype
/// $PROFILE.CurrentUserCurrentHost

//! Definition and cost
/// Selects the user profile for the particular host. This profile loads after the broader profile
/// scopes when profile startup is enabled.

//! Parameters, return value and failure states
/// Read in the target host. Choose a narrower profile when behavior should apply only there.
/// Returns a path. A host started with NoProfile skips startup loading while still exposing the
/// profile variable.

//! Platform and build
/// Windows PowerShell 5.1 and PowerShell 7 on Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_03_03
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.03-PROFILE-CurrentUserCurrentHost/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.03-PROFILE-CurrentUserCurrentHost/Example.ps1
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
