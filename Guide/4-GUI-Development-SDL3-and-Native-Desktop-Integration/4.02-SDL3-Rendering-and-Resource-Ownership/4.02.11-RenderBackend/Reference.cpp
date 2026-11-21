//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02.11] RenderBackend
//! ============================================================================
/// Index category: Frame Boundaries
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// struct RenderBackend;

//! Definition and cost
/// Encapsulates one complete frame from clear through texture draw and present. The caller holds
/// the UI thread and window ownership.

//! Parameters, return value and failure states
/// Pass a WindowState with an initialized renderer and live texture. Separate rendering from
/// state changes and worker tasks.
/// Returns after presenting or throws a diagnosed SDL failure. Clear the dirty flag only after
/// success.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_02_11
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.02-SDL3-Rendering-and-Resource-Ownership/4.02.11-RenderBackend/Example.cpp
