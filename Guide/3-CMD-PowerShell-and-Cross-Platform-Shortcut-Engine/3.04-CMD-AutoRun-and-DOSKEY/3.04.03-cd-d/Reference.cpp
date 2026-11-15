//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.04.03] cd /d
//! ============================================================================
/// Index category: CMD Startup and Macro Syntax
/// Header / Library: cmd.exe and doskey.exe · Windows console

//! Signature / Prototype
/// cd /d "<drive-and-directory>"

//! Definition and cost
/// Changes the current drive and directory in CMD. It runs as a shell builtin.

//! Parameters, return value and failure states
/// Pass a correctly quoted trusted directory. Validate paths separately from macro syntax.
/// Location changes in that CMD session, or an error is reported.

//! Platform and build
/// Windows · interactive CMD
/// From the repository root: cmake --build build --target guide_3_04_03
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.04-CMD-AutoRun-and-DOSKEY/3.04.03-cd-d/Example.cpp
/// DOSKEY expansion is supplied in macros.txt. A child process cannot change its parent shell
/// directory; type the macro in interactive CMD.
//# Interactive CMD companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.04-CMD-AutoRun-and-DOSKEY/3.04.03-cd-d/Example.cmd
