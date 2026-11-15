//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.03.07] Join-Path
//! ============================================================================
/// Index category: Function and Alias Forms
/// Header / Library: install.ps1 · Windows PowerShell 5.1 or PowerShell 7

//! Signature / Prototype
/// Join-Path -Path <String[]> -ChildPath <String> [-Resolve]

//! Definition and cost
/// Combines parent and child using provider-specific path rules. Resolve optionally resolves the
/// provider path.

//! Parameters, return value and failure states
/// Pass a parent path and child component. Use a trusted target profile and choose the provider
/// deliberately.
/// Returns joined path text or provider errors.

//! Platform and build
/// Windows PowerShell 5.1 and PowerShell 7 on Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_03_07
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.07-Join-Path/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.07-Join-Path/Example.ps1
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
