//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.08] PostQuitMessage
//! ============================================================================
/// Index category: Message Dispatch
/// Header / Library: <windows.h> · User32.lib

//! Signature / Prototype
/// VOID WINAPI PostQuitMessage(int nExitCode);

//! Definition and cost
/// Posts WM_QUIT for the current thread's message loop. This is a loop termination signal.

//! Parameters, return value and failure states
/// Pass the intended process exit code after the UI shutdown condition is reached.
/// Returns void. GetMessageW later returns zero and exposes the code in wParam.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_08
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.08-PostQuitMessage/Example.cpp
