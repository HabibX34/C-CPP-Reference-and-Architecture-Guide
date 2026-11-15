//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02.02] SDL_CreateRenderer
//! ============================================================================
/// Index category: Renderer Lifecycle
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// SDL_Renderer* SDL_CreateRenderer(SDL_Window* window, const char* name);

//! Definition and cost
/// Creates the SDL rendering backend for an existing window. The optional name selects a driver.

//! Parameters, return value and failure states
/// Pass a live SDL window and a driver name or null for automatic selection.
/// Returns a renderer or null. Query errors immediately after failure.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_02_02
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.02-SDL3-Rendering-and-Resource-Ownership/4.02.02-SDL-CreateRenderer/Example.cpp
