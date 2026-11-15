//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.02] Shortcut Model and Install Lifecycle
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Validated Definitions

//! ================================================================
//! [3.02.01] ShortcutDefinition
/// Header / Library  main.cpp · guide C++20 configuration and transaction
///
//! Signature / Prototype
/// struct ShortcutDefinition;
///
//! Core Definition
/// Combines a validated name with one typed action. Action type determines whether the shell itself
/// must change location or can run a child process.
//! Parameters and Return Value
/// Supply a declared name and NavigateAction, RunProgramAction or ShellMacroAction.
/// A definition enters the registry only after validation. Raw macro source needs explicit trusted
/// authoring.
//# Complete example  Guide/Examples/shortcut_model/main.cpp

//! ================================================================
//! [3.02.02] ShortcutRegistry
/// Header / Library  main.cpp · guide C++20 configuration and transaction
///
//! Signature / Prototype
/// class ShortcutRegistry;
///
//! Core Definition
/// Maintains a deterministic mapping from canonical names to definitions. A duplicate name would
/// shadow or replace an earlier action and is rejected by the example.
//! Parameters and Return Value
/// Insert one definition at a time. Decide precedence explicitly when loading layered
/// configuration.
/// Returns stable lookup results until mutation. Duplicate or malformed names are rejected.
//# Complete example  Guide/Examples/shortcut_model/main.cpp

//! ================================================================
//! [3.02.03] ShortcutNameValidator
/// Header / Library  main.cpp · guide C++20 configuration and transaction
///
//! Signature / Prototype
/// struct ShortcutNameValidator;
///
//! Core Definition
/// Checks a bounded ASCII identifier grammar shared by the example's generated startup
/// integrations. Names can be mapped to shell-specific spellings deliberately.
//! Parameters and Return Value
/// Pass a string view and reserve protected command names. The example allows lowercase ASCII,
/// digits after the first character and underscores.
/// Returns bool. Invalid names must not reach source rendering.
//# Complete example  Guide/Examples/shortcut_model/main.cpp

//! Navigation and Macros

//! ================================================================
//! [3.02.04] NavigateAction
/// Header / Library  main.cpp · guide C++20 configuration and transaction
///
//! Signature / Prototype
/// struct NavigateAction;
///
//! Core Definition
/// Stores a trusted absolute directory. Navigation runs inside the interactive shell so it changes
/// that shell's own working directory.
//! Parameters and Return Value
/// Provide an absolute directory path. Quote it as a shell literal when generating source.
/// The generated function reports location errors through the host shell. A child process cannot
/// change the parent's cwd.
//# Complete example  Guide/Examples/shortcut_model/main.cpp

//! ================================================================
//! [3.02.05] RunProgramAction
/// Header / Library  main.cpp · guide C++20 configuration and transaction
///
//! Signature / Prototype
/// struct RunProgramAction;
///
//! Core Definition
/// Stores an executable and an argument vector. A process launcher can transmit them without
/// evaluating shell operators.
//! Parameters and Return Value
/// Supply a trusted absolute executable and individually validated arguments.
/// Returns the invoked program's exit or launch outcome through the chosen runner.
//# Complete example  Guide/Examples/shortcut_model/main.cpp

//! ================================================================
//! [3.02.06] ShellMacroAction
/// Header / Library  main.cpp · guide C++20 configuration and transaction
///
//! Signature / Prototype
/// struct ShellMacroAction;
///
//! Core Definition
/// Represents deliberately authored shell source with a named dialect. This is an executable
/// configuration trust boundary.
//! Parameters and Return Value
/// Accept it only from an explicit local authoring path. Keep user-supplied values separate from
/// raw macro text.
/// A dialect mismatch or denied trust decision prevents rendering. Shell syntax validation cannot
/// establish the script's intent.
//# Complete example  Guide/Examples/shortcut_model/main.cpp

//! Preview Install and Recovery

//! ================================================================
//! [3.02.07] ShortcutInstaller
/// Header / Library  main.cpp · guide C++20 configuration and transaction
///
//! Signature / Prototype
/// struct ShortcutInstaller;
///
//! Core Definition
/// Stages a proposed startup file in the same directory, holds a cooperative lock and publishes it
/// after comparing the expected old bytes.
//! Parameters and Return Value
/// Provide a trusted path and desired bytes. Preview the delta and keep receipts scoped to the file
/// this operation owns.
/// Returns a receipt after publish or throws. Competing changes detected before publication cause a
/// conflict.
//# Complete example  Guide/Examples/shortcut_model/main.cpp

//! ================================================================
//! [3.02.08] InstallReceipt
/// Header / Library  main.cpp · guide C++20 configuration and transaction
///
//! Signature / Prototype
/// struct InstallReceipt;
///
//! Core Definition
/// Records the target and exact before/after bytes for a reversible operation in the example. A
/// deployed installer can persist a bounded versioned receipt privately.
//! Parameters and Return Value
/// Capture before state, including absence, and after state only for the committed file. Keep
/// receipts free of unrelated environment data.
/// The receipt identifies the owned update. A mismatch during uninstall requires reconciliation.
//# Complete example  Guide/Examples/shortcut_model/main.cpp

//! ================================================================
//! [3.02.09] RollbackPlan
/// Header / Library  main.cpp · guide C++20 configuration and transaction
///
//! Signature / Prototype
/// struct RollbackPlan;
///
//! Core Definition
/// Restores saved content or removes an originally absent file only when the current content still
/// equals the installation result.
//! Parameters and Return Value
/// Pass the receipt under the same lock policy. Account for profile edits by the user after
/// installation.
/// Returns after restore or raises a conflict. Avoid deleting or overwriting a changed file.
//# Complete example  Guide/Examples/shortcut_model/main.cpp

//! ================================================================
//! [3.02.10] StartupFileLock
/// Header / Library  main.cpp · guide C++20 configuration and transaction
///
//! Signature / Prototype
/// class StartupFileLock;
///
//! Core Definition
/// Uses atomic directory creation as a portable cooperative lock. It coordinates instances
/// following the same convention.
//! Parameters and Return Value
/// Use a sibling lock path in a private parent. Handle an existing lock as busy. Recover stale
/// locks only after establishing ownership.
/// Acquisition succeeds or throws. Scope exit removes only the owned empty lock directory.
//# Complete example  Guide/Examples/shortcut_model/main.cpp
