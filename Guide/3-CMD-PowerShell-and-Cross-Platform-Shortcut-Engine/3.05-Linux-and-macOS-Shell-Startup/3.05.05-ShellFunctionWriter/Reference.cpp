//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.05.05] ShellFunctionWriter
//! ============================================================================
/// Index category: Portable Functions and Executables
/// Header / Library: install.sh · Bash or Zsh startup files and POSIX shell installer

//! Signature / Prototype
/// shell_quote() { ...; }

//! Definition and cost
/// Renders a shell literal and a function using fixed syntax. The example writes a quoted
/// absolute path into a sourced function.

//! Parameters, return value and failure states
/// Pass an absolute directory without newlines. Escape apostrophes without evaluating the string.
/// Produces source text. Run the target shell's syntax check before publishing it.

//! Platform and build
/// Linux Bash and macOS Zsh or Bash
/// From the repository root: cmake --build build --target guide_3_05_05
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.05-ShellFunctionWriter/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.05-ShellFunctionWriter/Example.sh
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
