//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.01.12] FrameScheduler
//! ============================================================================
/// Index category: UI State and DPI
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// struct FrameScheduler;

//! Definition and cost
/// Runs one iteration that waits when all windows are clean and drains events and posted work
/// before rendering.

//! Parameters, return value and failure states
/// Provide a window registry and dispatcher. Mark affected windows dirty on exposure, resize or
/// state changes.
/// Returns whether the event loop should continue. Rendering errors propagate with SDL
/// diagnostics.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_01_12
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.01-SDL3-Lifecycle-and-Event-Loop/4.01.12-FrameScheduler/Example.cpp
