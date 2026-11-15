//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.10] UnregisterHotKey
//! ============================================================================
/// Index category: Global Hotkey Lifecycle
/// Header / Library: <windows.h> · User32.lib

//! Signature / Prototype
/// BOOL WINAPI UnregisterHotKey(HWND hWnd, int id);

//! Definition and cost
/// Removes the hotkey registration for that window or thread.

//! Parameters, return value and failure states
/// Supply the same HWND and ID used when registering. Release it before destroying its state.
/// Returns BOOL.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_10
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.10-UnregisterHotKey/Example.cpp
