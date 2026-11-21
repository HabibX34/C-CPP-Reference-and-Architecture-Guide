//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02.06] SDL_RenderPresent
//! ============================================================================
/// Index category: Frames and Presentation
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// bool SDL_RenderPresent(SDL_Renderer* renderer);

//! Definition and cost
/// Presents the completed render target for the window. The post-present backbuffer content must
/// be treated as invalid.

//! Parameters, return value and failure states
/// Call once for the frame after drawing all layers. Use the renderer's configured presentation
/// behavior.
/// Returns bool. An unchanged window can skip rendering until the next invalidation.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_02_06
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.02-SDL3-Rendering-and-Resource-Ownership/4.02.06-SDL-RenderPresent/Example.cpp
