//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.03.05] Set-Location
//! ============================================================================
/// Index category: Function and Alias Forms
/// Header / Library: install.ps1 · Windows PowerShell 5.1 or PowerShell 7

//! Signature / Prototype
/// Set-Location -LiteralPath <String> [-PassThru]

//! Definition and cost
/// Changes the current location of the PowerShell runspace or provider. This is an in-session
/// operation.

//! Parameters, return value and failure states
/// Use LiteralPath to prevent wildcard interpretation. Use ErrorAction Stop when the caller needs
/// a terminating failure.
/// Normally emits no object. PassThru returns location information. Invalid paths or access can
/// raise errors.

//! Platform and build
/// Windows PowerShell 5.1 and PowerShell 7 on Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_03_05
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.05-Set-Location/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.05-Set-Location/Example.ps1
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
