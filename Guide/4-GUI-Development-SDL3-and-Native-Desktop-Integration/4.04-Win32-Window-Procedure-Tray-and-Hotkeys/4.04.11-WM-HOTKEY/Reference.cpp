//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.11] WM_HOTKEY
//! ============================================================================
/// Index category: Global Hotkey Lifecycle
/// Header / Library: <windows.h> · User32.lib

//! Signature / Prototype
/// // Window message identifier. wParam is the hotkey ID.

//! Definition and cost
/// Notifies the application that a registered hotkey was activated. lParam packs modifiers and
/// the virtual-key code.

//! Parameters, return value and failure states
/// Check wParam before dispatching the application action. Keep UI actions on the owning thread.
/// Return a handled message result. Avoid expensive work inside WndProc.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_11
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.11-WM-HOTKEY/Example.cpp
