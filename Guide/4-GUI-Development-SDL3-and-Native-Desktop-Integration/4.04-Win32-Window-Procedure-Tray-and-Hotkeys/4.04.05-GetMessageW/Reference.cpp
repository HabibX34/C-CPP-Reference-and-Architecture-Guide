//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.05] GetMessageW
//! ============================================================================
/// Index category: Message Dispatch
/// Header / Library: <windows.h> · User32.lib

//! Signature / Prototype
/// BOOL WINAPI GetMessageW(LPMSG lpMsg, HWND hWnd, UINT min, UINT max);

//! Definition and cost
/// Gets the next message from the thread queue and can block. The result has three meanings
/// despite its BOOL type.

//! Parameters, return value and failure states
/// Pass writable MSG storage and an intentional filter, commonly null and zero bounds.
/// Positive means a message, zero means WM_QUIT, and -1 means error.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_05
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.05-GetMessageW/Example.cpp
