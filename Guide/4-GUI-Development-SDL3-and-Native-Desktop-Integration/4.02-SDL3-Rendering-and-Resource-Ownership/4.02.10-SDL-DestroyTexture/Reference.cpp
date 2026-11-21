//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02.10] SDL_DestroyTexture
//! ============================================================================
/// Index category: Texture Lifecycle and Drawing
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// void SDL_DestroyTexture(SDL_Texture* texture);

//! Definition and cost
/// Releases an SDL texture. The texture remains a renderer-specific object throughout its
/// lifetime.

//! Parameters, return value and failure states
/// Pass a valid owned texture on the required thread. Remove dependent draw references before
/// release.
/// Returns void.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_02_10
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.02-SDL3-Rendering-and-Resource-Ownership/4.02.10-SDL-DestroyTexture/Example.cpp
