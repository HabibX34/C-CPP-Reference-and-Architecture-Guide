//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02.07] SDL_CreateTexture
//! ============================================================================
/// Index category: Texture Lifecycle and Drawing
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// SDL_Texture* SDL_CreateTexture(SDL_Renderer* renderer, SDL_PixelFormat format, SDL_TextureAccess access, int w, int h);

//! Definition and cost
/// Creates a texture bound to a renderer and its chosen backend. Access mode controls update and
/// target usage.

//! Parameters, return value and failure states
/// Pass a supported format, access mode and valid size. Keep resources within the backend limits.
/// Returns a texture or null. Destroy it through the corresponding SDL renderer thread.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_02_07
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.02-SDL3-Rendering-and-Resource-Ownership/4.02.07-SDL-CreateTexture/Example.cpp
