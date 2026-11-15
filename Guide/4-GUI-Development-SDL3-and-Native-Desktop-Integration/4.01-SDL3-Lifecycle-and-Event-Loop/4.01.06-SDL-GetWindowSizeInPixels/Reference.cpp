//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.01.06] SDL_GetWindowSizeInPixels
//! ============================================================================
/// Index category: Window Management
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// bool SDL_GetWindowSizeInPixels(SDL_Window* window, int* w, int* h);

//! Definition and cost
/// Queries the current backing pixel dimensions for a window. Pixel size affects render targets
/// and DPI-sensitive resources.

//! Parameters, return value and failure states
/// Pass the window and optional output pointers. Requery on pixel-size changes.
/// Returns bool and writes the requested dimensions on success.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_01_06
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.01-SDL3-Lifecycle-and-Event-Loop/4.01.06-SDL-GetWindowSizeInPixels/Example.cpp
