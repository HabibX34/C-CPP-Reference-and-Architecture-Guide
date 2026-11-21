//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02.03] SDL_DestroyRenderer
//! ============================================================================
/// Index category: Renderer Lifecycle
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// void SDL_DestroyRenderer(SDL_Renderer* renderer);

//! Definition and cost
/// Destroys a renderer and its rendering resources. Any previously retained dependent texture
/// pointers are invalid.

//! Parameters, return value and failure states
/// Call on the main thread. Release explicitly owned textures before destroying their renderer.
/// Returns void.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_02_03
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.02-SDL3-Rendering-and-Resource-Ownership/4.02.03-SDL-DestroyRenderer/Example.cpp
