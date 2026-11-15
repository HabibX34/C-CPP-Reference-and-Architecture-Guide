//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.05.08] CausalBatch
//! ============================================================================
/// Index category: Sequences and Decoding
/// Header / Library: main.cpp · guide C++20 tokenizer and baseline model

//! Signature / Prototype
/// struct CausalBatch;

//! Definition and cost
/// Forms aligned input and one-position-shifted next-token targets from a sequence.

//! Parameters, return value and failure states
/// Provide at least two token IDs. Mask document boundaries or pack with separators in larger
/// datasets.
/// Returns equally sized inputs and targets.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_05_08
//# Complete program: Guide/6-AI-Models-from-Scratch/6.05-Language-Models-and-Tokenizers/6.05.08-CausalBatch/Example.cpp
