//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.01] RegisterClassExW
//! ============================================================================
/// Index category: Window Class and Creation
/// Header / Library: <windows.h> · User32.lib

//! Signature / Prototype
/// ATOM WINAPI RegisterClassExW(const WNDCLASSEXW* lpwcx);

//! Definition and cost
/// Registers a named wide window class and associates its window procedure.

//! Parameters, return value and failure states
/// Fill cbSize, module instance, class name, cursor and callback as needed.
/// Returns a nonzero atom or zero on failure.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_01
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.01-RegisterClassExW/Example.cpp
