//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.01.09] softmax
//! ============================================================================
/// Index category: Stable Probabilities and Loss
/// Header / Library: math.hpp · guide C++20 CPU tensor kernels

//! Signature / Prototype
/// std::vector<double> softmax(std::span<const double> logits);

//! Definition and cost
/// Converts logits to normalized probabilities using a shifted exponential.

//! Parameters, return value and failure states
/// Supply at least one finite logit. Select which dimension to normalize before calling.
/// Returns one probability per logit. Validate finite output before sampling.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_01_09
//# Complete program: Guide/6-AI-Models-from-Scratch/6.01-Tensor-and-Numeric-Foundation/6.01.09-softmax/Example.cpp
//# Additional example: Guide/6-AI-Models-from-Scratch/6.01-Tensor-and-Numeric-Foundation/6.01.09-softmax/02-Stable-Softmax.cpp
