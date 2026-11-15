//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.05] Linux and macOS Shell Startup
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Bash and Zsh Startup

//! ================================================================
//! [3.05.01] .bashrc
/// Header / Library  install.sh · Bash or Zsh startup files and POSIX shell installer
///
//! Signature / Prototype
/// # Interactive Bash startup file
///
//! Core Definition
/// Loads functions for an interactive non-login Bash session under its startup rules. Some login
/// profiles source it explicitly.
//! Parameters and Return Value
/// Select the actual user's file and test in the intended interactive mode. Use a managed source
/// block.
/// A missing file can be created on explicit install. Profile syntax errors can affect shell
/// startup.
//# Complete example  Guide/Examples/posix_rc/install.sh

//! ================================================================
//! [3.05.02] .bash_profile
/// Header / Library  install.sh · Bash or Zsh startup files and POSIX shell installer
///
//! Signature / Prototype
/// # Bash login startup file
///
//! Core Definition
/// One candidate for Bash login startup. The first readable file among .bash_profile, .bash_login
/// and .profile is used by Bash's documented rules.
//! Parameters and Return Value
/// Use the profile actually read by the login shell. Source .bashrc deliberately if desired and
/// appropriate.
/// A newly created higher-priority file can change which existing file loads. Preview the chosen
/// file before installing.
//# Complete example  Guide/Examples/posix_rc/install.sh

//! ================================================================
//! [3.05.03] .zshrc
/// Header / Library  install.sh · Bash or Zsh startup files and POSIX shell installer
///
//! Signature / Prototype
/// # Interactive Zsh startup file
///
//! Core Definition
/// Loads interactive Zsh configuration after early environment setup. ZDOTDIR can change its
/// directory.
//! Parameters and Return Value
/// Use the active ZDOTDIR or home fallback. Put interactive shortcuts in the interactive profile.
/// Loads on an eligible interactive invocation. Startup options can suppress it.
//# Complete example  Guide/Examples/posix_rc/install.sh

//! ================================================================
//! [3.05.04] .zprofile
/// Header / Library  install.sh · Bash or Zsh startup files and POSIX shell installer
///
//! Signature / Prototype
/// # Zsh login startup file
///
//! Core Definition
/// Loads login-session configuration before the interactive Zsh startup file when the shell is both
/// login and interactive.
//! Parameters and Return Value
/// Choose it only for login behavior. Prefer .zshrc for an interactive shortcut shared by both
/// modes.
/// Loads under Zsh's login startup rules. A different ZDOTDIR changes the path.
//# Complete example  Guide/Examples/posix_rc/install.sh

//! Portable Functions and Executables

//! ================================================================
//! [3.05.05] ShellFunctionWriter
/// Header / Library  install.sh · Bash or Zsh startup files and POSIX shell installer
///
//! Signature / Prototype
/// shell_quote() { ...; }
///
//! Core Definition
/// Renders a shell literal and a function using fixed syntax. The example writes a quoted absolute
/// path into a sourced function.
//! Parameters and Return Value
/// Pass an absolute directory without newlines. Escape apostrophes without evaluating the string.
/// Produces source text. Run the target shell's syntax check before publishing it.
//# Complete example  Guide/Examples/posix_rc/install.sh

//! ================================================================
//! [3.05.06] PosixShortcutInstaller
/// Header / Library  install.sh · Bash or Zsh startup files and POSIX shell installer
///
//! Signature / Prototype
/// # install.sh <preview|install|remove> <bash|zsh> <rc-file> <directory>
///
//! Core Definition
/// Uses a sibling lock and private stage file, verifies the managed block boundaries and atomically
/// moves validated text into place.
//! Parameters and Return Value
/// Pass a controlled startup file and an explicit operation. Test in a disposable home directory
/// first.
/// Returns success or a failure status. Existing unmatched or duplicate markers stop the edit.
//# Complete example  Guide/Examples/posix_rc/install.sh

//! ================================================================
//! [3.05.07] ShellIntegrationTests
/// Header / Library  install.sh · Bash or Zsh startup files and POSIX shell installer
///
//! Signature / Prototype
/// # bash -n file and zsh -n file, followed by an isolated interactive invocation
///
//! Core Definition
/// Checks syntax and live behavior separately. A noninteractive syntax check cannot prove the shell
/// actually loaded the intended startup profile.
//! Parameters and Return Value
/// Set a temporary HOME or ZDOTDIR and use the real host mode. Verify preview, idempotence,
/// navigation, rollback and bypass behavior.
/// Check exit status and pwd output, and compare the startup file before and after uninstall.
//# Complete example  Guide/Examples/posix_rc/install.sh
