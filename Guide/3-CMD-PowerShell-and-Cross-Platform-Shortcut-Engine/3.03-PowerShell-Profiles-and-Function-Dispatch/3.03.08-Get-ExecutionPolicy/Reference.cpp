//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.03.08] Get-ExecutionPolicy
//! ============================================================================
/// Index category: Policy and Syntax Validation
/// Header / Library: install.ps1 · Windows PowerShell 5.1 or PowerShell 7

//! Signature / Prototype
/// Get-ExecutionPolicy [[-Scope] <ExecutionPolicyScope>] [-List]

//! Definition and cost
/// Reports PowerShell's effective policy or configured scopes. Platform and policy precedence
/// affect behavior.

//! Parameters, return value and failure states
/// Use List for diagnosis. Respect the existing policy and any administrator policy.
/// Returns execution-policy information. Successful syntax parsing does not override execution
/// policy.

//! Platform and build
/// Windows PowerShell 5.1 and PowerShell 7 on Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_03_08
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.08-Get-ExecutionPolicy/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.08-Get-ExecutionPolicy/Example.ps1
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
