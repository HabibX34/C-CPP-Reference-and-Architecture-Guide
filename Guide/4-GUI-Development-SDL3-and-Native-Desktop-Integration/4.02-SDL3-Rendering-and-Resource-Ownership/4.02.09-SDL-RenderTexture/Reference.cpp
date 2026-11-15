//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02.09] SDL_RenderTexture
//! ============================================================================
/// Index category: Texture Lifecycle and Drawing
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// bool SDL_RenderTexture(SDL_Renderer* renderer, SDL_Texture* texture, const SDL_FRect* srcrect, const SDL_FRect* dstrect);

//! Definition and cost
/// Queues a textured draw using optional floating-point source and destination rectangles.

//! Parameters, return value and failure states
/// Use a texture owned by the same renderer. Null rectangles select the documented full regions.
/// Returns bool. Visible output follows a successful presentation.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_02_09
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.02-SDL3-Rendering-and-Resource-Ownership/4.02.09-SDL-RenderTexture/Example.cpp
