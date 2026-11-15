//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.05.02] .bash_profile
//! ============================================================================
/// Index category: Bash and Zsh Startup
/// Header / Library: install.sh · Bash or Zsh startup files and POSIX shell installer

//! Signature / Prototype
/// # Bash login startup file

//! Definition and cost
/// One candidate for Bash login startup. The first readable file among .bash_profile, .bash_login
/// and .profile is used by Bash's documented rules.

//! Parameters, return value and failure states
/// Use the profile actually read by the login shell. Source .bashrc deliberately if desired and
/// appropriate.
/// A newly created higher-priority file can change which existing file loads. Preview the chosen
/// file before installing.

//! Platform and build
/// Linux Bash and macOS Zsh or Bash
/// From the repository root: cmake --build build --target guide_3_05_02
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.02-bash-profile/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.02-bash-profile/Example.sh
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
