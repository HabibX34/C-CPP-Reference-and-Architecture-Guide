//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.05.01] CorpusSplit
//! ============================================================================
/// Index category: Corpus and Baseline
/// Header / Library: main.cpp · guide C++20 tokenizer and baseline model

//! Signature / Prototype
/// struct CorpusSplit;

//! Definition and cost
/// Separates training and evaluation documents before token statistics are fitted.

//! Parameters, return value and failure states
/// Split by document, source or time to avoid near-duplicate leakage. Preserve a deterministic
/// manifest.
/// Returns independent owned strings for the fixture.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_05_01
//# Complete program: Guide/6-AI-Models-from-Scratch/6.05-Language-Models-and-Tokenizers/6.05.01-CorpusSplit/Example.cpp
