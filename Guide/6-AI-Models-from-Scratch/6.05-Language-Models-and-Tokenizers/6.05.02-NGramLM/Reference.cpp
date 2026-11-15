//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.05.02] NGramLM
//! ============================================================================
/// Index category: Corpus and Baseline
/// Header / Library: main.cpp · guide C++20 tokenizer and baseline model

//! Signature / Prototype
/// class NGramLM;

//! Definition and cost
/// Counts adjacent token pairs and uses add-one smoothing to produce a conditional distribution.

//! Parameters, return value and failure states
/// Train with a fixed tokenizer vocabulary. Keep document boundary handling explicit.
/// Returns positive probabilities for in-vocabulary continuations. Unseen contexts use smoothing.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_05_02
//# Complete program: Guide/6-AI-Models-from-Scratch/6.05-Language-Models-and-Tokenizers/6.05.02-NGramLM/Example.cpp
