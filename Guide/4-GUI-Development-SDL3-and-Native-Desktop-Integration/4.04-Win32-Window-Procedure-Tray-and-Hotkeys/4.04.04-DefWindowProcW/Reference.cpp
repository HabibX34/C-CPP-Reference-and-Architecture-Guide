//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.04] DefWindowProcW
//! ============================================================================
/// Index category: Window Class and Creation
/// Header / Library: <windows.h> · User32.lib

//! Signature / Prototype
/// LRESULT WINAPI DefWindowProcW(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);

//! Definition and cost
/// Applies default behavior for unhandled window messages.

//! Parameters, return value and failure states
/// Pass the original window and message arguments when not providing custom behavior.
/// Returns the message-specific result.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_04
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.04-DefWindowProcW/Example.cpp
