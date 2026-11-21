//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.01.07] reduce_sum
//! ============================================================================
/// Index category: Core Operations
/// Header / Library: math.hpp · guide C++20 CPU tensor kernels

//! Signature / Prototype
/// double reduce_sum(std::span<const double> values);

//! Definition and cost
/// Performs an ordered scalar sum of all elements. Floating-point accumulation has rounding
/// error.

//! Parameters, return value and failure states
/// Pass a valid contiguous range. Use a compensated or wider reduction if the error budget
/// requires it.
/// Returns the sum and zero for an empty range.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_01_07
//# Complete program: Guide/6-AI-Models-from-Scratch/6.01-Tensor-and-Numeric-Foundation/6.01.07-reduce-sum/Example.cpp
