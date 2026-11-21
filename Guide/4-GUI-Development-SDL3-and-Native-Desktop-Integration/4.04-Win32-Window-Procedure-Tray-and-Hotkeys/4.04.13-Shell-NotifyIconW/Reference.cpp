//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.13] Shell_NotifyIconW
//! ============================================================================
/// Index category: Notification Area
/// Header / Library: <shellapi.h>, <windows.h> · Shell32.lib and User32.lib

//! Signature / Prototype
/// BOOL WINAPI Shell_NotifyIconW(DWORD dwMessage, PNOTIFYICONDATAW lpData);

//! Definition and cost
/// Adds, modifies, deletes or configures a shell notification-area icon. Explorer restart can
/// require re-registration.

//! Parameters, return value and failure states
/// Pass a supported NIM operation and matching populated data. Call NIM_SETVERSION after a
/// successful add.
/// Returns BOOL. Application state must tolerate icon registration failure.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_13
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.13-Shell-NotifyIconW/Example.cpp
