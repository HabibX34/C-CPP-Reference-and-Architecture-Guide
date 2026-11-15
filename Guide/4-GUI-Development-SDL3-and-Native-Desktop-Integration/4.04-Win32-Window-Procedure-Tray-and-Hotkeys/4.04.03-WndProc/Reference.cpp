//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.03] WndProc
//! ============================================================================
/// Index category: Window Class and Creation
/// Header / Library: <windows.h> · User32.lib

//! Signature / Prototype
/// LRESULT CALLBACK WndProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

//! Definition and cost
/// Dispatches native window messages for the example. Callback arguments are message-specific and
/// have pointer-sized types.

//! Parameters, return value and failure states
/// Decode parameters according to the message. Contain exceptions at the callback boundary.
/// Return the documented LRESULT for handled cases and delegate others.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_03
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.03-WndProc/Example.cpp
