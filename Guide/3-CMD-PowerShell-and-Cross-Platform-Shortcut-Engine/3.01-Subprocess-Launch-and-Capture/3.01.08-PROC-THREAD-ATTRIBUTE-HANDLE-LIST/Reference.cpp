//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.08] PROC_THREAD_ATTRIBUTE_HANDLE_LIST
//! ============================================================================
/// Index category: Win32 Launch and Handle Whitelist
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// // Process/thread attribute identifier macro from the Windows SDK.

//! Definition and cost
/// Selects an explicit array of inheritable handles for the child. It limits this launch's
/// inheritance independently of unrelated inheritable handles in the parent.

//! Parameters, return value and failure states
/// Pass HANDLE array and its byte length to UpdateProcThreadAttribute. Use real inheritable
/// handles and bInheritHandles TRUE.
/// The attribute call returns BOOL. Pseudo-handles are invalid entries.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_3_01_08
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.08-PROC-THREAD-ATTRIBUTE-HANDLE-LIST/Example.cpp
