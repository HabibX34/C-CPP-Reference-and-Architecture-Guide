//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.06.01] GpuTensorInterop
//! ============================================================================
/// Index category: Compute to Render Ownership
/// Header / Library: main.cpp · guide integration and recovery policy

//! Signature / Prototype
/// struct GpuTensorInterop;

//! Definition and cost
/// Carries an owned compute resource and the dependency that makes its data consumable. The
/// native SDL example binds one buffer across compute and graphics passes.

//! Parameters, return value and failure states
/// Validate backend identity, dtype, layout, byte size and visibility. Use an explicit copy if
/// providers cannot share the resource.
/// Returns a frame-consumable resource or reports a contract error.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_06_01
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.06-Integrated-AI-and-GUI-Architecture/7.06.01-GpuTensorInterop/Example.cpp
