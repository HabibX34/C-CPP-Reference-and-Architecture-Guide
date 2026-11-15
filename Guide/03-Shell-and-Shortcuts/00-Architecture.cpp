//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! CMD PowerShell and Cross Platform Shortcut Engine
//! ============================================================================
/// Architecture notes and reading order
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Process Runner Contract
/// The caller specifies executable, argument vector, environment policy, optional cwd, stdin bytes,
/// output budgets and deadline. Treat exit code, launch error, I/O error, timeout, cancellation and
/// truncation as separate results. A console-only CRT pipe can move blocking _popen and _pclose
/// work to a worker. Its one-direction stream is a poor fit for full-duplex capture. For a GUI, run
/// the native launcher away from the UI thread and post immutable results through a dispatcher.
///
/// Create three pipes before launch. Give the child only stdin read, stdout write and stderr write.
/// With CreateProcessW, combine STARTUPINFOEXW and a handle-list attribute with TRUE inheritance.
/// Set parent endpoints noninheritable, start suspended, assign the child to a kill-on-close Job
/// and then resume. Close the parent copies of the child endpoints immediately. Feed stdin and
/// drain stdout and stderr independently. Continue draining beyond the retained output budget so
/// the child can still finish. Close stdin after the payload so the child can observe EOF.
///
/// The launch fixture kills the Job on deadline, and terminates residual descendants when the
/// supervised leader exits so they cannot keep the pipes open. Job assignment can fail in
/// restricted hosts. The runner reports that failure and terminates the suspended child. A hard I/O
/// deadline or a process tree allowed to outlive the leader needs its own overlapped-pipe and
/// shutdown policy. Use close-on-exec acquisition and file actions for POSIX. Enforce descriptor
/// inheritance policy across cooperating launchers in the same process.
///

//! Data Model and Trust
/// Keep three distinct action kinds. Navigate changes the interactive shell's own cwd. RunProgram
/// carries structured arguments. ShellMacro contains executable source and requires intentional
/// local authoring for the specific dialect. Use a deterministic name map with bounded canonical
/// names. CRT argv quoting, CMD expansion and PowerShell parsing are three separate grammars. Keep
/// untrusted fields out of CMD text, and prefer PowerShell File with named script parameters over
/// building a Command string.
///

//! PowerShell Installation
/// Discover $PROFILE.CurrentUserCurrentHost or $PROFILE.CurrentUserAllHosts inside the actual
/// edition and host. Windows PowerShell 5.1 and PowerShell 7 can use different paths, including on
/// the same machine. The fixture renders a goto-proj function whose body calls Set-Location with
/// LiteralPath, validates the combined profile with Parser.ParseInput, stages a UTF-8 file and
/// applies the tagged block only on explicit install. Existing bytes outside the block are
/// retained. Remove compares the owned block structure and preserves unrelated text. Replacement
/// writes a backup. The example accepts a separate fixture path so all phases can be rehearsed
/// without editing a real profile.
///
/// The script respects the host execution policy. A syntax-valid profile still needs a successful
/// interactive startup test in the intended host. Windows PowerShell may need a BOM for non-ASCII
/// UTF-8 scripts. The fixture preserves the existing UTF-8 encoding convention and writes a BOM for
/// a newly created profile. Inspect existing startup logic before installing a function that could
/// shadow it.
///

//! CMD AutoRun and POSIX Startup
/// On Windows, save a trusted DOSKEY macro file in a user-controlled directory. The example writes
/// the exact per-user AutoRun value at HKCU\Software\Microsoft\Command Processor using REG_SZ. It
/// refuses to overwrite a foreign value and removes only its own exact value. A cooperative mutex
/// serializes instances in the same session. A separate registry editor can race a compare/write,
/// so verify the final data and reconcile conflicts. Open a fresh interactive CMD to test macros.
/// Use cmd.exe /d when invoking CMD as a subprocess that should bypass startup.
///
/// On Linux use the Bash startup file actually read by the chosen invocation. On macOS Zsh
/// typically uses .zshrc for interactive commands, with ZDOTDIR affecting location. Avoid creating
/// a new higher-priority login file without reviewing the shell's startup resolution. The POSIX
/// fixture requires an existing regular startup file. It validates shell syntax before rename and
/// uses tagged content so reinstall and removal have narrow scope. Test in a disposable home, with
/// an apostrophe and spaces in the target path.
///
/// Microsoft redirected child I/O
/// https://learn.microsoft.com/en-us/windows/win32/procthread/creating-a-child-process-with-redirected-input-and-output
/// Microsoft CMD switches and AutoRun
/// https://learn.microsoft.com/en-us/windows-server/administration/windows-commands/cmd
/// Microsoft DOSKEY macro grammar
/// https://learn.microsoft.com/en-us/windows-server/administration/windows-commands/doskey
/// PowerShell profiles and scopes
/// https://learn.microsoft.com/en-us/powershell/module/microsoft.powershell.core/about/about_profiles
/// GNU Bash startup rules
/// https://www.gnu.org/software/bash/manual/html_node/Bash-Startup-Files.html
/// Zsh startup files
/// https://zsh.sourceforge.io/Doc/Release/Files.html
