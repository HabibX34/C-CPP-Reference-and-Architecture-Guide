//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.01.01] Tensor
//! ============================================================================
/// Index category: CPU Tensor API
/// Header / Library: math.hpp · guide C++20 CPU tensor kernels

//! Signature / Prototype
/// struct Tensor;

//! Definition and cost
/// Owns a row-major matrix of double values with checked shape and element access.

//! Parameters, return value and failure states
/// Construct with positive rows and columns. Use row*columns+column only after bounds checks.
/// Allocates owned storage or throws for shape, bounds or capacity errors.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_01_01
//# Complete program: Guide/6-AI-Models-from-Scratch/6.01-Tensor-and-Numeric-Foundation/6.01.01-Tensor/Example.cpp
