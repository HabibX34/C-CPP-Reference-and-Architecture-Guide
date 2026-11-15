//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.01.06] compare_tensors
//! ============================================================================
/// Index category: CPU Reference and Benchmark
/// Header / Library: main.cpp · guide C++20 backend contracts

//! Signature / Prototype
/// bool compare_tensors(std::span<const float> a, std::span<const float> b, float absolute, float relative);

//! Definition and cost
/// Checks each pair against absolute plus relative error tolerance and rejects nonfinite values.

//! Parameters, return value and failure states
/// Use the tolerance appropriate to dtype, accumulation mode and input scale.
/// Returns false on shape mismatch, invalid tolerance or any differing element beyond the bound.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_01_06
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.01-GPU-Execution-and-Memory/7.01.06-compare-tensors/Example.cpp
