//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.03.09] Parser.ParseInput
//! ============================================================================
/// Index category: Policy and Syntax Validation
/// Header / Library: install.ps1 · Windows PowerShell 5.1 or PowerShell 7

//! Signature / Prototype
/// static ScriptBlockAst ParseInput(string input, out Token[] tokens, out ParseError[] errors);

//! Definition and cost
/// Parses text into a PowerShell AST and reports lexical and syntax diagnostics without executing
/// the source.

//! Parameters, return value and failure states
/// Pass proposed text and inspect all reported parse errors before publishing.
/// Returns an AST and output arrays. A valid AST can still have unsafe or failing runtime
/// behavior.

//! Platform and build
/// Windows PowerShell 5.1 and PowerShell 7 on Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_03_09
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.09-Parser-ParseInput/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.03-PowerShell-Profiles-and-Function-Dispatch/3.03.09-Parser-ParseInput/Example.ps1
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
