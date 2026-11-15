//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.05.03] perplexity
//! ============================================================================
/// Index category: Corpus and Baseline
/// Header / Library: main.cpp · guide C++20 tokenizer and baseline model

//! Signature / Prototype
/// double perplexity(const NGramLM& model, std::span<const int> tokens);

//! Definition and cost
/// Exponentiates mean next-token negative log-likelihood. Tokenization affects the scale.

//! Parameters, return value and failure states
/// Supply at least two held-out tokens and the same vocabulary as training.
/// Returns a positive metric. Compare models under compatible tokenization and evaluation
/// conditions.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_05_03
//# Complete program: Guide/6-AI-Models-from-Scratch/6.05-Language-Models-and-Tokenizers/6.05.03-perplexity/Example.cpp
