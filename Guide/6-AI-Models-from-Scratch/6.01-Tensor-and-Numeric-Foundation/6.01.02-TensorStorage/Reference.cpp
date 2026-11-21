//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.01.02] TensorStorage
//! ============================================================================
/// Index category: CPU Tensor API
/// Header / Library: math.hpp · guide C++20 CPU tensor kernels

//! Signature / Prototype
/// using TensorStorage = std::vector<double>;

//! Definition and cost
/// A contiguous owning backing store for scalar CPU values.

//! Parameters, return value and failure states
/// Size it from the checked element count. Keep it unmoved and unresized while views borrow its
/// bytes.
/// Provides contiguous element access. Allocation can fail.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_01_02
//# Complete program: Guide/6-AI-Models-from-Scratch/6.01-Tensor-and-Numeric-Foundation/6.01.02-TensorStorage/Example.cpp
