//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.05.03] .zshrc
//! ============================================================================
/// Index category: Bash and Zsh Startup
/// Header / Library: install.sh · Bash or Zsh startup files and POSIX shell installer

//! Signature / Prototype
/// # Interactive Zsh startup file

//! Definition and cost
/// Loads interactive Zsh configuration after early environment setup. ZDOTDIR can change its
/// directory.

//! Parameters, return value and failure states
/// Use the active ZDOTDIR or home fallback. Put interactive shortcuts in the interactive profile.
/// Loads on an eligible interactive invocation. Startup options can suppress it.

//! Platform and build
/// Linux Bash and macOS Zsh or Bash
/// From the repository root: cmake --build build --target guide_3_05_03
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.03-zshrc/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.03-zshrc/Example.sh
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
