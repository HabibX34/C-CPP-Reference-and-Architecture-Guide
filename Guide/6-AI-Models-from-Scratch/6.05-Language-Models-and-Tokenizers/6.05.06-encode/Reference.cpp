//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.05.06] encode
//! ============================================================================
/// Index category: Subword Tokenization
/// Header / Library: main.cpp · guide C++20 tokenizer and baseline model

//! Signature / Prototype
/// std::vector<int> BpeTokenizer::encode(std::string_view text) const;

//! Definition and cost
/// Maps bytes to base IDs and applies learned merges in rank order.

//! Parameters, return value and failure states
/// Pass raw bytes. Normalize Unicode outside the tokenizer only under an explicit corpus policy.
/// Returns token IDs. Bound corpus chunks and tokenizer size before processing untrusted data.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_05_06
//# Complete program: Guide/6-AI-Models-from-Scratch/6.05-Language-Models-and-Tokenizers/6.05.06-encode/Example.cpp
