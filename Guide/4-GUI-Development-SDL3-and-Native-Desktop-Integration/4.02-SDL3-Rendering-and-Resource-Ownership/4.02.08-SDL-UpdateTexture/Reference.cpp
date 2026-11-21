//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02.08] SDL_UpdateTexture
//! ============================================================================
/// Index category: Texture Lifecycle and Drawing
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// bool SDL_UpdateTexture(SDL_Texture* texture, const SDL_Rect* rect, const void* pixels, int pitch);

//! Definition and cost
/// Transfers caller-provided pixels to a texture or subrectangle. Pitch is bytes per source row.

//! Parameters, return value and failure states
/// Pass a compatible format, valid region, source pointer and pitch. Use a deliberate upload path
/// for high-frequency updates.
/// Returns bool. The source must remain valid during the call.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_02_08
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.02-SDL3-Rendering-and-Resource-Ownership/4.02.08-SDL-UpdateTexture/Example.cpp
