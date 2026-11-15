//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.04.02] doskey /macrofile
//! ============================================================================
/// Index category: CMD Startup and Macro Syntax
/// Header / Library: cmd.exe and doskey.exe · Windows console

//! Signature / Prototype
/// doskey.exe /macrofile=<filename>

//! Definition and cost
/// Loads DOSKEY macro definitions into the console session. Macro availability depends on the
/// executable and interactive console input behavior.

//! Parameters, return value and failure states
/// Supply a controlled macro file with one name=definition per line. Keep macro expansion tokens
/// such as $* deliberate.
/// Reports failures through command status and diagnostics. Test macros in a new interactive CMD
/// session.

//! Platform and build
/// Windows · interactive CMD
/// From the repository root: cmake --build build --target guide_3_04_02
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.04-CMD-AutoRun-and-DOSKEY/3.04.02-doskey-macrofile/Example.cpp
//# Interactive CMD companion: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.04-CMD-AutoRun-and-DOSKEY/3.04.02-doskey-macrofile/Example.cmd
