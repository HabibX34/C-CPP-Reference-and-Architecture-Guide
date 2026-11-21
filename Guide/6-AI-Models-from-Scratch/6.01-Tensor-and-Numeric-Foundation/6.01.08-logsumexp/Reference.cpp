//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.01.08] logsumexp
//! ============================================================================
/// Index category: Core Operations
/// Header / Library: math.hpp · guide C++20 CPU tensor kernels

//! Signature / Prototype
/// double logsumexp(std::span<const double> values);

//! Definition and cost
/// Computes log(sum(exp(x))) by subtracting the maximum before exponentiating.

//! Parameters, return value and failure states
/// Pass a nonempty range of finite logits for this implementation.
/// Returns the stable log normalizer or throws for an invalid input range.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_01_08
//# Complete program: Guide/6-AI-Models-from-Scratch/6.01-Tensor-and-Numeric-Foundation/6.01.08-logsumexp/Example.cpp
