//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.03] PowerShell Profiles and Function Dispatch
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Profile Discovery

//! ================================================================
//! [3.03.01] $PROFILE
/// Header / Library  install.ps1 · Windows PowerShell 5.1 or PowerShell 7
///
//! Signature / Prototype
/// $PROFILE
///
//! Core Definition
/// A shell variable whose string value selects the current-user current-host profile path. It also
/// exposes other profile locations as properties.
//! Parameters and Return Value
/// Read it in the actual target host and edition. Command-line hosts and editor hosts can use
/// different paths.
/// Returns a path even when the profile file does not exist.
//# Complete example  Guide/Examples/powershell_profile/install.ps1

//! ================================================================
//! [3.03.02] $PROFILE.CurrentUserAllHosts
/// Header / Library  install.ps1 · Windows PowerShell 5.1 or PowerShell 7
///
//! Signature / Prototype
/// $PROFILE.CurrentUserAllHosts
///
//! Core Definition
/// Selects the current user's profile shared across hosts of that PowerShell installation.
//! Parameters and Return Value
/// Read it from the actual target host. Choose it when all hosts in that edition should load the
/// function.
/// Returns a path. It does not automatically cross from Windows PowerShell to PowerShell 7.
//# Complete example  Guide/Examples/powershell_profile/install.ps1

//! ================================================================
//! [3.03.03] $PROFILE.CurrentUserCurrentHost
/// Header / Library  install.ps1 · Windows PowerShell 5.1 or PowerShell 7
///
//! Signature / Prototype
/// $PROFILE.CurrentUserCurrentHost
///
//! Core Definition
/// Selects the user profile for the particular host. This profile loads after the broader profile
/// scopes when profile startup is enabled.
//! Parameters and Return Value
/// Read in the target host. Choose a narrower profile when behavior should apply only there.
/// Returns a path. A host started with NoProfile skips startup loading while still exposing the
/// profile variable.
//# Complete example  Guide/Examples/powershell_profile/install.ps1

//! Function and Alias Forms

//! ================================================================
//! [3.03.04] function
/// Header / Library  install.ps1 · Windows PowerShell 5.1 or PowerShell 7
///
//! Signature / Prototype
/// function goto-proj { Set-Location -LiteralPath 'C:\Dev\Project' }
///
//! Core Definition
/// Creates a named PowerShell function. Loading it into the profile's scope makes it available to
/// later commands in that shell.
//! Parameters and Return Value
/// Give it a valid name and script block. Render embedded single quotes as doubled quotes in a
/// single-quoted literal.
/// Invoking the function runs the body. Use an explicit error policy for cmdlets that otherwise
/// report nonterminating errors.
//# Complete example  Guide/Examples/powershell_profile/install.ps1

//! ================================================================
//! [3.03.05] Set-Location
/// Header / Library  install.ps1 · Windows PowerShell 5.1 or PowerShell 7
///
//! Signature / Prototype
/// Set-Location -LiteralPath <String> [-PassThru]
///
//! Core Definition
/// Changes the current location of the PowerShell runspace or provider. This is an in-session
/// operation.
//! Parameters and Return Value
/// Use LiteralPath to prevent wildcard interpretation. Use ErrorAction Stop when the caller needs a
/// terminating failure.
/// Normally emits no object. PassThru returns location information. Invalid paths or access can
/// raise errors.
//# Complete example  Guide/Examples/powershell_profile/install.ps1

//! ================================================================
//! [3.03.06] Set-Alias
/// Header / Library  install.ps1 · Windows PowerShell 5.1 or PowerShell 7
///
//! Signature / Prototype
/// Set-Alias -Name <String> -Value <String> [-Scope <String>] [-Force]
///
//! Core Definition
/// Maps a name to a command name in the chosen session scope. It does not attach fixed arguments.
//! Parameters and Return Value
/// Provide a valid alias name and target command. Use a function for bound arguments and
/// navigation.
/// Normally emits no object. Scope, protected names and existing definitions can prevent
/// registration.
//# Complete example  Guide/Examples/powershell_profile/install.ps1

//! ================================================================
//! [3.03.07] Join-Path
/// Header / Library  install.ps1 · Windows PowerShell 5.1 or PowerShell 7
///
//! Signature / Prototype
/// Join-Path -Path <String[]> -ChildPath <String> [-Resolve]
///
//! Core Definition
/// Combines parent and child using provider-specific path rules. Resolve optionally resolves the
/// provider path.
//! Parameters and Return Value
/// Pass a parent path and child component. Use a trusted target profile and choose the provider
/// deliberately.
/// Returns joined path text or provider errors.
//# Complete example  Guide/Examples/powershell_profile/install.ps1

//! Policy and Syntax Validation

//! ================================================================
//! [3.03.08] Get-ExecutionPolicy
/// Header / Library  install.ps1 · Windows PowerShell 5.1 or PowerShell 7
///
//! Signature / Prototype
/// Get-ExecutionPolicy [[-Scope] <ExecutionPolicyScope>] [-List]
///
//! Core Definition
/// Reports PowerShell's effective policy or configured scopes. Platform and policy precedence
/// affect behavior.
//! Parameters and Return Value
/// Use List for diagnosis. Respect the existing policy and any administrator policy.
/// Returns execution-policy information. Successful syntax parsing does not override execution
/// policy.
//# Complete example  Guide/Examples/powershell_profile/install.ps1

//! ================================================================
//! [3.03.09] Parser.ParseInput
/// Header / Library  install.ps1 · Windows PowerShell 5.1 or PowerShell 7
///
//! Signature / Prototype
/// static ScriptBlockAst ParseInput(string input, out Token[] tokens, out ParseError[] errors);
///
//! Core Definition
/// Parses text into a PowerShell AST and reports lexical and syntax diagnostics without executing
/// the source.
//! Parameters and Return Value
/// Pass proposed text and inspect all reported parse errors before publishing.
/// Returns an AST and output arrays. A valid AST can still have unsafe or failing runtime behavior.
//# Complete example  Guide/Examples/powershell_profile/install.ps1

//! ================================================================
//! [3.03.10] PowerShellProfileWriter
/// Header / Library  install.ps1 · Windows PowerShell 5.1 or PowerShell 7
///
//! Signature / Prototype
/// function PowerShellProfileWriter { ... }
///
//! Core Definition
/// Renders and validates one tagged block, preserving unrelated profile text and publishing only
/// after explicit install or removal.
//! Parameters and Return Value
/// Use the intended host profile path, a trusted directory and an explicit action. The example
/// supports UTF-8 profiles and keeps a backup on replacement.
/// Preview reports the proposed block. Duplicate or incomplete markers, encoding errors and
/// concurrent changes stop the operation.
//# Complete example  Guide/Examples/powershell_profile/install.ps1
