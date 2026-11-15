//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.04.09] CmdAutoRunInstaller
//! ============================================================================
/// Index category: Registry Write and Restore
/// Header / Library: <windows.h> · Advapi32.lib

//! Signature / Prototype
/// struct CmdAutoRunInstaller;

//! Definition and cost
/// Generates a bounded DOSKEY loader command, refuses to replace a foreign AutoRun value and
/// uninstalls only its exact value.

//! Parameters, return value and failure states
/// Supply a controlled existing macro file under the user account and an explicit action.
/// Cooperating installers must serialize their compare/write.
/// Install is idempotent for the same value. Foreign edits produce a conflict. A startup with /d
/// bypasses the value.

//! Platform and build
/// Windows · interactive CMD
/// From the repository root: cmake --build build --target guide_3_04_09
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.04-CMD-AutoRun-and-DOSKEY/3.04.09-CmdAutoRunInstaller/Example.cpp
