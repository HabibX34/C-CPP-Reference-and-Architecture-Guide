//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02.12] DirtyWindowPolicy
//! ============================================================================
/// Index category: Frame Boundaries
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// struct DirtyWindowPolicy;

//! Definition and cost
/// Marks a window dirty when exposed, resized or otherwise invalidated. This is per-window state.

//! Parameters, return value and failure states
/// Feed window events and explicit model changes to the policy. Animated content needs scheduled
/// invalidation.
/// Dirty windows render once per iteration. Clean windows can wait for input.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_02_12
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.02-SDL3-Rendering-and-Resource-Ownership/4.02.12-DirtyWindowPolicy/Example.cpp
