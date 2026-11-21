//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.05.07] decode
//! ============================================================================
/// Index category: Subword Tokenization
/// Header / Library: main.cpp · guide C++20 tokenizer and baseline model

//! Signature / Prototype
/// std::string BpeTokenizer::decode(std::span<const int> tokens) const;

//! Definition and cost
/// Concatenates byte spellings for token IDs. Output is a byte string.

//! Parameters, return value and failure states
/// Pass IDs within the trained vocabulary. Decode complete sequences before validating text
/// encoding.
/// Returns reconstructed bytes or throws on an invalid token.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_05_07
//# Complete program: Guide/6-AI-Models-from-Scratch/6.05-Language-Models-and-Tokenizers/6.05.07-decode/Example.cpp
