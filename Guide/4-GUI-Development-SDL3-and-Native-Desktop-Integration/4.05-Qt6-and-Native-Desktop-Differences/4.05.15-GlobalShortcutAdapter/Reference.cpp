//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.15] GlobalShortcutAdapter
//! ============================================================================
/// Index category: Portability Boundaries
/// Header / Library: main.cpp · guide desktop adapter contracts

//! Signature / Prototype
/// struct GlobalShortcutAdapter;

//! Definition and cost
/// Normalizes registered, denied and unsupported results while preserving platform-specific
/// permission handling.

//! Parameters, return value and failure states
/// Register a stable app action and route activations to the UI dispatcher. Release on shutdown.
/// Returns a structured state. A denied hotkey does not prevent normal controls from working.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_4_05_15
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.15-GlobalShortcutAdapter/Example.cpp
