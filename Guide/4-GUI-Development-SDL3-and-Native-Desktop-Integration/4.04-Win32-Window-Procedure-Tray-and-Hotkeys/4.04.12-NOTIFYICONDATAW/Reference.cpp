//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.12] NOTIFYICONDATAW
//! ============================================================================
/// Index category: Notification Area
/// Header / Library: <shellapi.h>, <windows.h> · Shell32.lib and User32.lib

//! Signature / Prototype
/// typedef struct _NOTIFYICONDATAW NOTIFYICONDATAW;

//! Definition and cost
/// Describes a notification-area icon, identity, callback message and supported content fields.
/// The cbSize field identifies structure size.

//! Parameters, return value and failure states
/// Initialize the structure, use a stable window/ID or GUID and set the matching uFlags.
/// Used by Shell_NotifyIconW. A version change is requested with a separate call.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_12
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.12-NOTIFYICONDATAW/Example.cpp
