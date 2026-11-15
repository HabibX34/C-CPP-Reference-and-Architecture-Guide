//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.10] UpdateProcThreadAttribute
//! ============================================================================
/// Index category: Attribute List Lifecycle
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI UpdateProcThreadAttribute(LPPROC_THREAD_ATTRIBUTE_LIST list, DWORD flags, DWORD_PTR attribute, PVOID value, SIZE_T size, PVOID previous, PSIZE_T returned);

//! Definition and cost
/// Associates the specified startup attribute with caller-owned value storage.

//! Parameters, return value and failure states
/// Pass the initialized list, zero flags, valid attribute identifier, value and size. Pass null
/// for reserved outputs.
/// Returns BOOL. Keep value storage valid until the attribute list is deleted as documented.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_3_01_10
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.10-UpdateProcThreadAttribute/Example.cpp
