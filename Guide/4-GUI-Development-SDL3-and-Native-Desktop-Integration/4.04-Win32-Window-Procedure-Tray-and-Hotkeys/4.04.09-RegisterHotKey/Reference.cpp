//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.09] RegisterHotKey
//! ============================================================================
/// Index category: Global Hotkey Lifecycle
/// Header / Library: <windows.h> · User32.lib

//! Signature / Prototype
/// BOOL WINAPI RegisterHotKey(HWND hWnd, int id, UINT fsModifiers, UINT vk);

//! Definition and cost
/// Registers a system hotkey associated with a window or thread. The OS routes matching input as
/// WM_HOTKEY.

//! Parameters, return value and failure states
/// Supply a unique application ID, modifiers and virtual-key code. Handle collisions and reserved
/// combinations.
/// Returns BOOL. Unregister the same window and ID when finished.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_09
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.09-RegisterHotKey/Example.cpp
