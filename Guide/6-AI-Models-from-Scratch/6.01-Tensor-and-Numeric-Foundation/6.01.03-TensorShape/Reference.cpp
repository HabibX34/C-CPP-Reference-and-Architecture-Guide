//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.01.03] TensorShape
//! ============================================================================
/// Index category: CPU Tensor API
/// Header / Library: math.hpp · guide C++20 CPU tensor kernels

//! Signature / Prototype
/// struct TensorShape;

//! Definition and cost
/// Carries rows and columns and computes a checked product. Shape and storage are validated
/// together.

//! Parameters, return value and failure states
/// Pass positive extents below the example's element budget.
/// Returns the element count or throws for zero, overflow or excessive size.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_01_03
//# Complete program: Guide/6-AI-Models-from-Scratch/6.01-Tensor-and-Numeric-Foundation/6.01.03-TensorShape/Example.cpp
