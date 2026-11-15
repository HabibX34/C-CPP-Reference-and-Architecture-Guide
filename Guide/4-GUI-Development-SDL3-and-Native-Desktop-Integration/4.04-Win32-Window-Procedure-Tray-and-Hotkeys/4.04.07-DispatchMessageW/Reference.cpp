//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.07] DispatchMessageW
//! ============================================================================
/// Index category: Message Dispatch
/// Header / Library: <windows.h> · User32.lib

//! Signature / Prototype
/// LRESULT WINAPI DispatchMessageW(const MSG* lpMsg);

//! Definition and cost
/// Routes a queued message to its window callback or supported timer callback.

//! Parameters, return value and failure states
/// Pass a retrieved MSG. Keep window-owned state valid through callback execution.
/// Returns the callback result as applicable.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_07
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.07-DispatchMessageW/Example.cpp
