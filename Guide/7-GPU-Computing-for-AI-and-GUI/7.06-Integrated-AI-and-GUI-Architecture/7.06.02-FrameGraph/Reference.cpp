//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.06.02] FrameGraph
//! ============================================================================
/// Index category: Compute to Render Ownership
/// Header / Library: main.cpp · guide integration and recovery policy

//! Signature / Prototype
/// struct FrameGraph;

//! Definition and cost
/// Schedules upload, compute and graphics consumption in dependency order. The example tests
/// sequence ordering and resource ownership.

//! Parameters, return value and failure states
/// Record read/write roles and tie resources to submission lifetime. Insert native barriers for
/// the chosen API.
/// Produces an ordered batch or a validation failure.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_06_02
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.06-Integrated-AI-and-GUI-Architecture/7.06.02-FrameGraph/Example.cpp
