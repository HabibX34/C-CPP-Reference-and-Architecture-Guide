//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02.05] SDL_RenderClear
//! ============================================================================
/// Index category: Frames and Presentation
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// bool SDL_RenderClear(SDL_Renderer* renderer);

//! Definition and cost
/// Clears the current rendering target using the draw color. It applies to the whole target
/// rather than the current viewport region.

//! Parameters, return value and failure states
/// Pass an initialized renderer with the intended active target and draw color.
/// Returns bool. Check before adding later draw operations.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_02_05
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.02-SDL3-Rendering-and-Resource-Ownership/4.02.05-SDL-RenderClear/Example.cpp
