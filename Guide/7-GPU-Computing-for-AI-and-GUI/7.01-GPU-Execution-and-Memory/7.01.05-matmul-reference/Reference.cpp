//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.01.05] matmul_reference
//! ============================================================================
/// Index category: CPU Reference and Benchmark
/// Header / Library: main.cpp · guide C++20 backend contracts

//! Signature / Prototype
/// std::vector<float> matmul_reference(GemmShape shape, std::span<const float> a, std::span<const float> b);

//! Definition and cost
/// Computes a row-major matrix product with double accumulation for comparison.

//! Parameters, return value and failure states
/// Pass exact M×K and K×N element counts. Validate dimensions before multiplication.
/// Returns M×N reference values or throws for an invalid size.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_01_05
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.01-GPU-Execution-and-Memory/7.01.05-matmul-reference/Example.cpp
//# Additional example: Guide/7-GPU-Computing-for-AI-and-GUI/7.01-GPU-Execution-and-Memory/7.01.05-matmul-reference/02-Rectangular-Matrices.cpp
