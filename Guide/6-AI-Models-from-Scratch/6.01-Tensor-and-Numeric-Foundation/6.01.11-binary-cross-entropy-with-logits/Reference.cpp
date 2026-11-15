//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.01.11] binary_cross_entropy_with_logits
//! ============================================================================
/// Index category: Stable Probabilities and Loss
/// Header / Library: math.hpp · guide C++20 CPU tensor kernels

//! Signature / Prototype
/// double binary_cross_entropy_with_logits(double logit, double target);

//! Definition and cost
/// Computes binary logistic loss with max, abs and log1p to avoid unstable explicit
/// probabilities.

//! Parameters, return value and failure states
/// Pass a finite logit and a target in [0,1].
/// Returns the scalar loss or raises validation failure.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_01_11
//# Complete program: Guide/6-AI-Models-from-Scratch/6.01-Tensor-and-Numeric-Foundation/6.01.11-binary-cross-entropy-with-logits/Example.cpp
