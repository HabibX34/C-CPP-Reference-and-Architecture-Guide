//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.05.04] .zprofile
//! ============================================================================
/// Index category: Bash and Zsh Startup
/// Header / Library: install.sh · Bash or Zsh startup files and POSIX shell installer

//! Signature / Prototype
/// # Zsh login startup file

//! Definition and cost
/// Loads login-session configuration before the interactive Zsh startup file when the shell is
/// both login and interactive.

//! Parameters, return value and failure states
/// Choose it only for login behavior. Prefer .zshrc for an interactive shortcut shared by both
/// modes.
/// Loads under Zsh's login startup rules. A different ZDOTDIR changes the path.

//! Platform and build
/// Linux Bash and macOS Zsh or Bash
/// From the repository root: cmake --build build --target guide_3_05_04
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.04-zprofile/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.04-zprofile/Example.sh
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
