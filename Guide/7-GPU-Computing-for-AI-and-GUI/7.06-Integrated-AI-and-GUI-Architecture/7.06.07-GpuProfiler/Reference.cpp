//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.06.07] GpuProfiler
//! ============================================================================
/// Index category: Monitoring and Recovery
/// Header / Library: main.cpp · guide integration and recovery policy

//! Signature / Prototype
/// struct GpuProfiler;

//! Definition and cost
/// Distinguishes host wall time from device events. The portable fixture records host duration
/// only.

//! Parameters, return value and failure states
/// Warm up, measure repeated runs and track transfer, compute and present independently.
/// Returns timing measurements with an explicit scope and unit.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_06_07
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.06-Integrated-AI-and-GUI-Architecture/7.06.07-GpuProfiler/Example.cpp
