//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.05.05] BpeTokenizer
//! ============================================================================
/// Index category: Subword Tokenization
/// Header / Library: main.cpp · guide C++20 tokenizer and baseline model

//! Signature / Prototype
/// class BpeTokenizer;

//! Definition and cost
/// Owns merge order and token byte spellings. The base vocabulary contains all byte values.

//! Parameters, return value and failure states
/// Use the same version during training, validation and generation. Keep ID order stable.
/// Provides reversible text/ID conversion for supported data.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_05_05
//# Complete program: Guide/6-AI-Models-from-Scratch/6.05-Language-Models-and-Tokenizers/6.05.05-BpeTokenizer/Example.cpp
