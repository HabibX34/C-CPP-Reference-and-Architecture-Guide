//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.04.01] cmd.exe /d
//! ============================================================================
/// Index category: CMD Startup and Macro Syntax
/// Header / Library: cmd.exe and doskey.exe · Windows console

//! Signature / Prototype
/// cmd.exe /d [/s] /c <trusted-command-text>

//! Definition and cost
/// Disables Command Processor AutoRun for the process. This makes controlled noninteractive shell
/// invocations independent of interactive macro bootstrap.

//! Parameters, return value and failure states
/// Pass /d before the command selector. Use a fixed reviewed command string for /c.
/// Returns an exit status. Startup profiles and DOSKEY expansion have their own interactive
/// behavior.

//! Platform and build
/// Windows · interactive CMD
/// From the repository root: cmake --build build --target guide_3_04_01
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.04-CMD-AutoRun-and-DOSKEY/3.04.01-cmd-exe-d/Example.cpp
//# Interactive CMD companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.04-CMD-AutoRun-and-DOSKEY/3.04.01-cmd-exe-d/Example.cmd
