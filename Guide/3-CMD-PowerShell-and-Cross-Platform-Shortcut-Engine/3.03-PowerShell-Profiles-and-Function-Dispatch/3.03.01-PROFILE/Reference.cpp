//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.03.01] $PROFILE
//! ============================================================================
/// Index category: Profile Discovery
/// Header / Library: install.ps1 · Windows PowerShell 5.1 or PowerShell 7

//! Signature / Prototype
/// $PROFILE

//! Definition and cost
/// A shell variable whose string value selects the current-user current-host profile path. It
/// also exposes other profile locations as properties.

//! Parameters, return value and failure states
/// Read it in the actual target host and edition. Command-line hosts and editor hosts can use
/// different paths.
/// Returns a path even when the profile file does not exist.

//! Platform and build
/// Windows PowerShell 5.1 and PowerShell 7 on Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_03_01
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.01-PROFILE/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.01-PROFILE/Example.ps1
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
