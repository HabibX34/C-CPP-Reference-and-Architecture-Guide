//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.05.07] ShellIntegrationTests
//! ============================================================================
/// Index category: Portable Functions and Executables
/// Header / Library: install.sh · Bash or Zsh startup files and POSIX shell installer

//! Signature / Prototype
/// # bash -n file and zsh -n file, followed by an isolated interactive invocation

//! Definition and cost
/// Checks syntax and live behavior separately. A noninteractive syntax check cannot prove the
/// shell actually loaded the intended startup profile.

//! Parameters, return value and failure states
/// Set a temporary HOME or ZDOTDIR and use the real host mode. Verify preview, idempotence,
/// navigation, rollback and bypass behavior.
/// Check exit status and pwd output, and compare the startup file before and after uninstall.

//! Platform and build
/// Linux Bash and macOS Zsh or Bash
/// From the repository root: cmake --build build --target guide_3_05_07
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.07-ShellIntegrationTests/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.07-ShellIntegrationTests/Example.sh
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
