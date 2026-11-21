//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.01.05] SDL_DestroyWindow
//! ============================================================================
/// Index category: Window Management
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// void SDL_DestroyWindow(SDL_Window* window);

//! Definition and cost
/// Destroys SDL's window and its native resources. Retained IDs or pointers can no longer be used
/// as live windows.

//! Parameters, return value and failure states
/// Pass an owned window on the UI thread. Release the renderer and dependent resources first.
/// Returns void. Remove the window from the application registry.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_01_05
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.01-SDL3-Lifecycle-and-Event-Loop/4.01.05-SDL-DestroyWindow/Example.cpp
