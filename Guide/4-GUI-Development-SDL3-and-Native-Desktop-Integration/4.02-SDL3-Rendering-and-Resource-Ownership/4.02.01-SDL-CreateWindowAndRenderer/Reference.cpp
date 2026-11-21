//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02.01] SDL_CreateWindowAndRenderer
//! ============================================================================
/// Index category: Renderer Lifecycle
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// bool SDL_CreateWindowAndRenderer(const char* title, int width, int height, SDL_WindowFlags window_flags, SDL_Window** window, SDL_Renderer** renderer);

//! Definition and cost
/// Creates a window and its default SDL renderer together. It offers a compact initialization
/// path for the common 2D case.

//! Parameters, return value and failure states
/// Pass a UTF-8 title, size, flags and output storage for both handles.
/// Returns bool. Own successful handles and destroy the renderer before the window.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_02_01
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.02-SDL3-Rendering-and-Resource-Ownership/4.02.01-SDL-CreateWindowAndRenderer/Example.cpp
