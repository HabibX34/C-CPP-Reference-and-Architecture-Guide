//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.05.06] PosixShortcutInstaller
//! ============================================================================
/// Index category: Portable Functions and Executables
/// Header / Library: install.sh · Bash or Zsh startup files and POSIX shell installer

//! Signature / Prototype
/// # install.sh <preview|install|remove> <bash|zsh> <rc-file> <directory>

//! Definition and cost
/// Uses a sibling lock and private stage file, verifies the managed block boundaries and
/// atomically moves validated text into place.

//! Parameters, return value and failure states
/// Pass a controlled startup file and an explicit operation. Test in a disposable home directory
/// first.
/// Returns success or a failure status. Existing unmatched or duplicate markers stop the edit.

//! Platform and build
/// Linux Bash and macOS Zsh or Bash
/// From the repository root: cmake --build build --target guide_3_05_06
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.06-PosixShortcutInstaller/Example.cpp
//# Native shell companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.05-Linux-and-macOS-Shell-Startup/3.05.06-PosixShortcutInstaller/Example.sh
/// The C++ program displays the native script. Execute that companion in the named shell to
/// exercise shell-specific builtins in their own process.
