//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.01.07] GemmBenchmark
//! ============================================================================
/// Index category: CPU Reference and Benchmark
/// Header / Library: main.cpp · guide C++20 backend contracts

//! Signature / Prototype
/// struct GemmBenchmark;

//! Definition and cost
/// Separates correctness from timing and records a warmup and measured CPU pass in the fixture.

//! Parameters, return value and failure states
/// Use matching data, sizes and precision. For GPU timing use native events and report transfer
/// separately.
/// Returns duration for a measured operation. Do not infer hardware throughput from the CPU
/// fixture.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_01_07
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.01-GPU-Execution-and-Memory/7.01.07-GemmBenchmark/Example.cpp
