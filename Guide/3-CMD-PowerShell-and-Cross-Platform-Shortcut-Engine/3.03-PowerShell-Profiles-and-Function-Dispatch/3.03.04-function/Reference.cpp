//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.03.04] function
//! ============================================================================
/// Index category: Function and Alias Forms
/// Header / Library: install.ps1 · Windows PowerShell 5.1 or PowerShell 7

//! Signature / Prototype
/// function goto-proj { Set-Location -LiteralPath 'C:\Dev\Project' }

//! Definition and cost
/// Creates a named PowerShell function. Loading it into the profile's scope makes it available to
/// later commands in that shell.

//! Parameters, return value and failure states
/// Give it a valid name and script block. Render embedded single quotes as doubled quotes in a
/// single-quoted literal.
/// Invoking the function runs the body. Use an explicit error policy for cmdlets that otherwise
/// report nonterminating errors.

//! Platform and build
/// Windows PowerShell 5.1 and PowerShell 7 on Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_03_04
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.04-function/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.04-function/Example.ps1
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
