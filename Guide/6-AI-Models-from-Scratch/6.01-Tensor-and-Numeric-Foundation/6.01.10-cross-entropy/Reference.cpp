//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.01.10] cross_entropy
//! ============================================================================
/// Index category: Stable Probabilities and Loss
/// Header / Library: math.hpp · guide C++20 CPU tensor kernels

//! Signature / Prototype
/// double cross_entropy(std::span<const double> logits, std::size_t target);

//! Definition and cost
/// Computes negative log-likelihood for one target class as logsumexp minus the target logit.

//! Parameters, return value and failure states
/// Pass finite logits and an in-range class index. Aggregate examples with a consistent mean or
/// sum policy.
/// Returns loss in nats. Invalid labels raise an exception.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_01_10
//# Complete program: Guide/6-AI-Models-from-Scratch/6.01-Tensor-and-Numeric-Foundation/6.01.10-cross-entropy/Example.cpp
