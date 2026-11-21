//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.05.10] top_k_sample
//! ============================================================================
/// Index category: Sequences and Decoding
/// Header / Library: main.cpp · guide C++20 tokenizer and baseline model

//! Signature / Prototype
/// int top_k_sample(std::span<const double> logits, std::size_t k, std::mt19937& rng);

//! Definition and cost
/// Selects the k highest-logit candidates and samples from their renormalized weights.

//! Parameters, return value and failure states
/// Require 1≤k≤vocabulary size. Use a stable tie policy.
/// Returns an index among the selected candidates.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_05_10
//# Complete program: Guide/6-AI-Models-from-Scratch/6.05-Language-Models-and-Tokenizers/6.05.10-top-k-sample/Example.cpp
