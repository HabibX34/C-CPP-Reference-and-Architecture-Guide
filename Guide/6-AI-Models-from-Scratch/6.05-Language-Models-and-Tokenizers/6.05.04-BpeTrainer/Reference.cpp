//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.05.04] BpeTrainer
//! ============================================================================
/// Index category: Subword Tokenization
/// Header / Library: main.cpp · guide C++20 tokenizer and baseline model

//! Signature / Prototype
/// struct BpeTrainer;

//! Definition and cost
/// Repeatedly merges a frequent adjacent pair over a byte corpus using deterministic tie
/// breaking.

//! Parameters, return value and failure states
/// Pass training bytes and a bounded number of merge steps. Keep learned merge ranks with the
/// model.
/// Returns a tokenizer with reversible merge metadata.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_05_04
//# Complete program: Guide/6-AI-Models-from-Scratch/6.05-Language-Models-and-Tokenizers/6.05.04-BpeTrainer/Example.cpp
