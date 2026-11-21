//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.05.01] .bashrc
//! ============================================================================
/// Index category: Bash and Zsh Startup
/// Header / Library: install.sh · Bash or Zsh startup files and POSIX shell installer

//! Signature / Prototype
/// # Interactive Bash startup file

//! Definition and cost
/// Loads functions for an interactive non-login Bash session under its startup rules. Some login
/// profiles source it explicitly.

//! Parameters, return value and failure states
/// Select the actual user's file and test in the intended interactive mode. Use a managed source
/// block.
/// A missing file can be created on explicit install. Profile syntax errors can affect shell
/// startup.

//! Platform and build
/// Linux Bash and macOS Zsh or Bash
/// From the repository root: cmake --build build --target guide_3_05_01
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.01-bashrc/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.01-bashrc/Example.sh
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
