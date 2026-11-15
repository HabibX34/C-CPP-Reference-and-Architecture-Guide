//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.07] STARTUPINFOEXW
//! ============================================================================
/// Index category: Win32 Launch and Handle Whitelist
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// typedef struct _STARTUPINFOEXW { STARTUPINFOW StartupInfo; LPPROC_THREAD_ATTRIBUTE_LIST lpAttributeList; } STARTUPINFOEXW, *LPSTARTUPINFOEXW;

//! Definition and cost
/// Extends startup information with a process/thread attribute list. The base structure carries
/// redirected standard handles.

//! Parameters, return value and failure states
/// Zero-initialize, set StartupInfo.cb to sizeof(STARTUPINFOEXW), set STARTF_USESTDHANDLES and
/// provide the initialized list.
/// Its storage and pointed-to handles must remain valid for the create call. The attribute list
/// has a separate teardown.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_3_01_07
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.07-STARTUPINFOEXW/Example.cpp
