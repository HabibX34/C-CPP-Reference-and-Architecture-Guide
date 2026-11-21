//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.14] RegisterWindowMessageW
//! ============================================================================
/// Index category: Notification Area
/// Header / Library: <shellapi.h>, <windows.h> · Shell32.lib and User32.lib

//! Signature / Prototype
/// UINT WINAPI RegisterWindowMessageW(LPCWSTR lpString);

//! Definition and cost
/// Obtains a system-wide registered message identifier for the supplied name.

//! Parameters, return value and failure states
/// Pass the named message, such as TaskbarCreated for shell restart handling.
/// Returns the message identifier or zero on failure.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_14
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.14-RegisterWindowMessageW/Example.cpp
