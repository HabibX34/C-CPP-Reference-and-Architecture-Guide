//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.01.02] SDL_Quit
//! ============================================================================
/// Index category: Initialize and Shut Down
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// void SDL_Quit(void);

//! Definition and cost
/// Shuts down SDL subsystems and global state. Order application-owned resources before global
/// shutdown.

//! Parameters, return value and failure states
/// Call on the main thread after stopping workers that use SDL and destroying dependent
/// resources.
/// Returns void. Initialize again before creating new dependent objects.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_01_02
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.01-SDL3-Lifecycle-and-Event-Loop/4.01.02-SDL-Quit/Example.cpp
