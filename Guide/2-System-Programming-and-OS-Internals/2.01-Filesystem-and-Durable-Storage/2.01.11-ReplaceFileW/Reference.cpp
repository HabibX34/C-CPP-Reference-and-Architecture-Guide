//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.11] ReplaceFileW
//! ============================================================================
/// Index category: Atomic Replacement
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI ReplaceFileW(LPCWSTR replaced, LPCWSTR replacement, LPCWSTR backup, DWORD flags, LPVOID exclude, LPVOID reserved);

//! Definition and cost
/// Replaces an existing file with another and applies the documented metadata and backup policy.

//! Parameters, return value and failure states
/// Use wide paths and distinct sibling files on the same volume. Pass null for the two reserved
/// pointers.
/// Returns BOOL. Reconcile the target, staged and backup paths for documented partial failure
/// cases.

//! Platform and build
/// Windows · local volume
/// From the repository root: cmake --build build --target guide_2_01_11
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.11-ReplaceFileW/Example.cpp
