//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.11] DeleteProcThreadAttributeList
//! ============================================================================
/// Index category: Attribute List Lifecycle
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// VOID WINAPI DeleteProcThreadAttributeList(LPPROC_THREAD_ATTRIBUTE_LIST list);

//! Definition and cost
/// Destroys the initialized list's internal state. It leaves responsibility for freeing the
/// backing allocation with the caller.

//! Parameters, return value and failure states
/// Pass an initialized list after process creation and all dependent calls complete.
/// Returns void. Free the caller's backing allocation separately.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_3_01_11
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.11-DeleteProcThreadAttributeList/Example.cpp
