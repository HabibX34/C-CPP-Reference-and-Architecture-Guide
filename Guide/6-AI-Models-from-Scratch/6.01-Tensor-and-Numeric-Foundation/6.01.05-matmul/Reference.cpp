//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.01.05] matmul
//! ============================================================================
/// Index category: Core Operations
/// Header / Library: math.hpp · guide C++20 CPU tensor kernels

//! Signature / Prototype
/// Tensor matmul(const Tensor& a, const Tensor& b);

//! Definition and cost
/// Computes C[i,j] = sum_k A[i,k] B[k,j] using a scalar CPU loop with row-major storage.

//! Parameters, return value and failure states
/// Pass A with shape M×K and B with shape K×N. Verify shapes before allocating M×N.
/// Returns the product or throws on incompatible shapes.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_01_05
//# Complete program: Guide/6-AI-Models-from-Scratch/6.01-Tensor-and-Numeric-Foundation/6.01.05-matmul/Example.cpp
