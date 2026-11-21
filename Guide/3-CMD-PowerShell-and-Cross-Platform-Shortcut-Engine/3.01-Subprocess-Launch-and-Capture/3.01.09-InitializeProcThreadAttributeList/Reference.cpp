//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.09] InitializeProcThreadAttributeList
//! ============================================================================
/// Index category: Attribute List Lifecycle
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI InitializeProcThreadAttributeList(LPPROC_THREAD_ATTRIBUTE_LIST list, DWORD count, DWORD flags, PSIZE_T size);

//! Definition and cost
/// Sizes and initializes a caller-owned opaque attribute buffer. The initial null-buffer call is
/// a sizing probe.

//! Parameters, return value and failure states
/// Pass the attribute count and zero flags. Allocate aligned storage for the reported byte size
/// and call again.
/// Returns BOOL. The expected initial failure provides required bytes. Check the second result
/// independently.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_3_01_09
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.09-InitializeProcThreadAttributeList/Example.cpp
