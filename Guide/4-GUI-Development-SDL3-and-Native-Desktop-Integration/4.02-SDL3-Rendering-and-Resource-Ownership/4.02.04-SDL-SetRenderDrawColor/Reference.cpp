//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02.04] SDL_SetRenderDrawColor
//! ============================================================================
/// Index category: Frames and Presentation
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// bool SDL_SetRenderDrawColor(SDL_Renderer* renderer, Uint8 r, Uint8 g, Uint8 b, Uint8 a);

//! Definition and cost
/// Sets renderer state used by clear and primitive drawing operations. Color is passed in 8-bit
/// channels.

//! Parameters, return value and failure states
/// Pass a live renderer and red, green, blue and alpha channels.
/// Returns bool. Use a separate blend state where needed.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_02_04
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.02-SDL3-Rendering-and-Resource-Ownership/4.02.04-SDL-SetRenderDrawColor/Example.cpp
