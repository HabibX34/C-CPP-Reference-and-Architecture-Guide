//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.06.04] BackendCapabilities
//! ============================================================================
/// Index category: Multi Backend Routing
/// Header / Library: main.cpp · guide integration and recovery policy

//! Signature / Prototype
/// struct BackendCapabilities;

//! Definition and cost
/// Describes the result of probing required compute and GUI features. The advertised list is
/// platform-dependent.

//! Parameters, return value and failure states
/// Probe format, queue, precision, memory and presentation support at runtime. Avoid selecting by
/// OS name alone.
/// Carries capability facts for the selector.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_06_04
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.06-Integrated-AI-and-GUI-Architecture/7.06.04-BackendCapabilities/Example.cpp
