//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.06.05] BackendSelector
//! ============================================================================
/// Index category: Multi Backend Routing
/// Header / Library: main.cpp · guide integration and recovery policy

//! Signature / Prototype
/// struct BackendSelector;

//! Definition and cost
/// Chooses a compatible backend in a deterministic preference order.

//! Parameters, return value and failure states
/// Pass probed candidates and required capabilities. Choose compute-only and render-sharing modes
/// explicitly.
/// Returns a selected candidate or the documented fallback.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_06_05
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.06-Integrated-AI-and-GUI-Architecture/7.06.05-BackendSelector/Example.cpp
