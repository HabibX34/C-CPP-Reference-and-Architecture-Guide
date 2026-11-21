//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.01.04] SDL_CreateWindow
//! ============================================================================
/// Index category: Window Management
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// SDL_Window* SDL_CreateWindow(const char* title, int w, int h, SDL_WindowFlags flags);

//! Definition and cost
/// Creates a native window through SDL's chosen video backend. Window size and pixel size can
/// differ at high density.

//! Parameters, return value and failure states
/// Pass a UTF-8 title, positive logical dimensions and flags appropriate for the renderer. Call
/// on the main thread.
/// Returns a window pointer or null. Destroy owned windows with SDL_DestroyWindow.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_01_04
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.01-SDL3-Lifecycle-and-Event-Loop/4.01.04-SDL-CreateWindow/Example.cpp
