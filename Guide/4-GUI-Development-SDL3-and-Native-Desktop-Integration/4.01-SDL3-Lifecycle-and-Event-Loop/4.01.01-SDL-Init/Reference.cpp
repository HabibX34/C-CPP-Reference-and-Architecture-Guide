//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.01.01] SDL_Init
//! ============================================================================
/// Index category: Initialize and Shut Down
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// bool SDL_Init(SDL_InitFlags flags);

//! Definition and cost
/// Initializes requested subsystems and their dependencies. Video and UI operations follow SDL's
/// main-thread rules.

//! Parameters, return value and failure states
/// Pass flags such as SDL_INIT_VIDEO. Initialize before creating video resources.
/// Returns true or false. Inspect SDL_GetError on failure.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_01_01
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.01-SDL3-Lifecycle-and-Event-Loop/4.01.01-SDL-Init/Example.cpp
