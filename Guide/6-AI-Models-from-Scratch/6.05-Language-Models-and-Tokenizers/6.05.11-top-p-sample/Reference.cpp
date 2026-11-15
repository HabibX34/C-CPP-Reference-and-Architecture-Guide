//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.05.11] top_p_sample
//! ============================================================================
/// Index category: Sequences and Decoding
/// Header / Library: main.cpp · guide C++20 tokenizer and baseline model

//! Signature / Prototype
/// int top_p_sample(std::span<const double> logits, double p, std::mt19937& rng);

//! Definition and cost
/// Sorts by probability and retains the smallest ranked prefix meeting cumulative probability p,
/// then samples from it.

//! Parameters, return value and failure states
/// Provide 0<p≤1 and at least one finite logit.
/// Returns a retained vocabulary index.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_05_11
//# Complete program: Guide/6-AI-Models-from-Scratch/6.05-Language-Models-and-Tokenizers/6.05.11-top-p-sample/Example.cpp
