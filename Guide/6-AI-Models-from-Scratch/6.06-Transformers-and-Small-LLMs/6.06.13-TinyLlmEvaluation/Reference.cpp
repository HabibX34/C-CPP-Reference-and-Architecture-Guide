//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.13] TinyLlmEvaluation
//! ============================================================================
/// Index category: Train, Generate and Measure
/// Header / Library: main.cpp and tape.hpp · guide C++20 decoder-only transformer

//! Signature / Prototype
/// struct TinyLlmEvaluation;

//! Definition and cost
/// Computes held-out mean next-token cross-entropy and perplexity under the causal model.

//! Parameters, return value and failure states
/// Supply a held-out sequence with at least two IDs. Report tokenizer and dataset split with the
/// metric.
/// Returns loss and perplexity. It measures the fixture task, not broad language quality.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_06_13
//# Complete program: Guide/6-AI-Models-from-Scratch/6.06-Transformers-and-Small-LLMs/6.06.13-TinyLlmEvaluation/Example.cpp
