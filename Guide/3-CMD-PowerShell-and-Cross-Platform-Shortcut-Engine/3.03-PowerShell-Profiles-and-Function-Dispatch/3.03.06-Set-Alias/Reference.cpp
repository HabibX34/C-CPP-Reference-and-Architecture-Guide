//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.03.06] Set-Alias
//! ============================================================================
/// Index category: Function and Alias Forms
/// Header / Library: install.ps1 · Windows PowerShell 5.1 or PowerShell 7

//! Signature / Prototype
/// Set-Alias -Name <String> -Value <String> [-Scope <String>] [-Force]

//! Definition and cost
/// Maps a name to a command name in the chosen session scope. It does not attach fixed arguments.

//! Parameters, return value and failure states
/// Provide a valid alias name and target command. Use a function for bound arguments and
/// navigation.
/// Normally emits no object. Scope, protected names and existing definitions can prevent
/// registration.

//! Platform and build
/// Windows PowerShell 5.1 and PowerShell 7 on Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_03_06
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.06-Set-Alias/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.06-Set-Alias/Example.ps1
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
/// Set-Alias is demonstrated by the explicit -SessionAlias switch. Dot-source the script to
/// retain a session function and alias; persistent navigation is rendered into the profile by the
/// installer.
