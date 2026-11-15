//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.06] TranslateMessage
//! ============================================================================
/// Index category: Message Dispatch
/// Header / Library: <windows.h> · User32.lib

//! Signature / Prototype
/// BOOL WINAPI TranslateMessage(const MSG* lpMsg);

//! Definition and cost
/// Translates eligible key messages into character messages posted to the queue. It leaves the
/// original message available to dispatch.

//! Parameters, return value and failure states
/// Pass the retrieved MSG. Account for accelerator or dialog handling first when present.
/// Returns BOOL with the documented key-message behavior.

//! Platform and build
/// Windows · Explorer desktop session
/// From the repository root: cmake --build build --target guide_4_04_06
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.04-Win32-Window-Procedure-Tray-and-Hotkeys/4.04.06-TranslateMessage/Example.cpp
