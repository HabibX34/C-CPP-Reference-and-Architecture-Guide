//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.02] CreateWindowExW
//! ============================================================================
/// Index category: Window Class and Creation
/// Header / Library: <windows.h> · User32.lib

//! Signature / Prototype
/// HWND WINAPI CreateWindowExW(DWORD exStyle, LPCWSTR className, LPCWSTR name, DWORD style, int x, int y, int width, int height, HWND parent, HMENU menu, HINSTANCE instance, LPVOID param);

//! Definition and cost
/// Creates a native window and can invoke its callback before returning. Application state can be
/// passed through the creation data.

//! Parameters, return value and failure states
/// Provide a registered class and valid instance. In WM_NCCREATE, install state before later
/// messages use it.
/// Returns HWND or null. Destroy a successful window through DestroyWindow.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_02
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.02-CreateWindowExW/Example.cpp
