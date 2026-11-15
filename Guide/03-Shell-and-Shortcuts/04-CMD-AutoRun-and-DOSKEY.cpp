//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.04] CMD AutoRun and DOSKEY
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! CMD Startup and Macro Syntax

//! ================================================================
//! [3.04.01] cmd.exe /d
/// Header / Library  cmd.exe and doskey.exe · Windows console
///
//! Signature / Prototype
/// cmd.exe /d [/s] /c <trusted-command-text>
///
//! Core Definition
/// Disables Command Processor AutoRun for the process. This makes controlled noninteractive shell
/// invocations independent of interactive macro bootstrap.
//! Parameters and Return Value
/// Pass /d before the command selector. Use a fixed reviewed command string for /c.
/// Returns an exit status. Startup profiles and DOSKEY expansion have their own interactive
/// behavior.
//# Complete example  Guide/Examples/cmd_install/main.cpp

//! ================================================================
//! [3.04.02] doskey /macrofile
/// Header / Library  cmd.exe and doskey.exe · Windows console
///
//! Signature / Prototype
/// doskey.exe /macrofile=<filename>
///
//! Core Definition
/// Loads DOSKEY macro definitions into the console session. Macro availability depends on the
/// executable and interactive console input behavior.
//! Parameters and Return Value
/// Supply a controlled macro file with one name=definition per line. Keep macro expansion tokens
/// such as $* deliberate.
/// Reports failures through command status and diagnostics. Test macros in a new interactive CMD
/// session.
//# Complete example  Guide/Examples/cmd_install/main.cpp

//! ================================================================
//! [3.04.03] cd /d
/// Header / Library  cmd.exe and doskey.exe · Windows console
///
//! Signature / Prototype
/// cd /d "<drive-and-directory>"
///
//! Core Definition
/// Changes the current drive and directory in CMD. It runs as a shell builtin.
//! Parameters and Return Value
/// Pass a correctly quoted trusted directory. Validate paths separately from macro syntax.
/// Location changes in that CMD session, or an error is reported.
//# Complete example  Guide/Examples/cmd_install/main.cpp

//! Registry Open and Query

//! ================================================================
//! [3.04.04] RegCreateKeyExW
/// Header / Library  <windows.h> · Advapi32.lib
///
//! Signature / Prototype
/// LSTATUS WINAPI RegCreateKeyExW(HKEY key, LPCWSTR subkey, DWORD reserved, LPWSTR cls, DWORD options, REGSAM access, const LPSECURITY_ATTRIBUTES security, PHKEY result, LPDWORD disposition);
///
//! Core Definition
/// Opens or creates a registry key with requested access. The disposition can distinguish newly
/// created and existing keys.
//! Parameters and Return Value
/// Pass HKCU and the exact Command Processor subkey for a current-user install. Request only
/// necessary read and write access.
/// Returns ERROR_SUCCESS or a direct Win32 status. Close the returned HKEY with RegCloseKey.
//# Complete example  Guide/Examples/cmd_install/main.cpp

//! ================================================================
//! [3.04.05] RegGetValueW
/// Header / Library  <windows.h> · Advapi32.lib
///
//! Signature / Prototype
/// LSTATUS WINAPI RegGetValueW(HKEY key, LPCWSTR subkey, LPCWSTR value, DWORD flags, LPDWORD type, PVOID data, LPDWORD size);
///
//! Core Definition
/// Reads a registry value with optional type filtering. A null data pointer can query the byte
/// count before reading.
//! Parameters and Return Value
/// Pass type flags and RRF_NOEXPAND when preserving the raw stored data. Repeat or fail safely if
/// the value changes during sizing.
/// Returns a direct status and fills requested outputs on success. ERROR_FILE_NOT_FOUND represents
/// absence.
//# Complete example  Guide/Examples/cmd_install/main.cpp

//! ================================================================
//! [3.04.06] RegCloseKey
/// Header / Library  <windows.h> · Advapi32.lib
///
//! Signature / Prototype
/// LSTATUS WINAPI RegCloseKey(HKEY hKey);
///
//! Core Definition
/// Releases the opened registry key reference. Predefined roots are handled under the registry
/// API's rules.
//! Parameters and Return Value
/// Pass the key handle this code opened. Use it before process shutdown and after pending
/// operations.
/// Returns ERROR_SUCCESS or a direct error value.
//# Complete example  Guide/Examples/cmd_install/main.cpp

//! Registry Write and Restore

//! ================================================================
//! [3.04.07] RegSetValueExW
/// Header / Library  <windows.h> · Advapi32.lib
///
//! Signature / Prototype
/// LSTATUS WINAPI RegSetValueExW(HKEY key, LPCWSTR name, DWORD reserved, DWORD type, const BYTE* data, DWORD size);
///
//! Core Definition
/// Sets a typed registry value. Writing AutoRun changes behavior of later CMD startups under the
/// configured scope.
//! Parameters and Return Value
/// Use REG_SZ with the byte count including the terminating wide null. Compare ownership before
/// modifying a preexisting value.
/// Returns a direct status. Re-read to verify the resulting data when an installer must issue a
/// receipt.
//# Complete example  Guide/Examples/cmd_install/main.cpp

//! ================================================================
//! [3.04.08] RegDeleteValueW
/// Header / Library  <windows.h> · Advapi32.lib
///
//! Signature / Prototype
/// LSTATUS WINAPI RegDeleteValueW(HKEY key, LPCWSTR name);
///
//! Core Definition
/// Removes one value from the opened key. The parent key and unrelated values remain available.
//! Parameters and Return Value
/// Pass the owned value name after comparing its live data with the recorded value.
/// Returns a direct status. Absence and access failure are distinguishable.
//# Complete example  Guide/Examples/cmd_install/main.cpp

//! ================================================================
//! [3.04.09] CmdAutoRunInstaller
/// Header / Library  <windows.h> · Advapi32.lib
///
//! Signature / Prototype
/// struct CmdAutoRunInstaller;
///
//! Core Definition
/// Generates a bounded DOSKEY loader command, refuses to replace a foreign AutoRun value and
/// uninstalls only its exact value.
//! Parameters and Return Value
/// Supply a controlled existing macro file under the user account and an explicit action.
/// Cooperating installers must serialize their compare/write.
/// Install is idempotent for the same value. Foreign edits produce a conflict. A startup with /d
/// bypasses the value.
//# Complete example  Guide/Examples/cmd_install/main.cpp
