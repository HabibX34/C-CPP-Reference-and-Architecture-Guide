//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.11] generate
//! ============================================================================
/// Index category: Train, Generate and Measure
/// Header / Library: main.cpp and tape.hpp · guide C++20 decoder-only transformer

//! Signature / Prototype
/// std::vector<int> generate(const DecoderOnlyLM& model, std::span<const int> prompt, std::size_t count);

//! Definition and cost
/// Prefills the prompt, selects tokens greedily and reuses the KV cache during decoding.

//! Parameters, return value and failure states
/// Pass valid prompt IDs and a count within the context budget. Add stop tokens and stochastic
/// sampling when appropriate.
/// Returns new token IDs. The same model shape and tokenizer must be used throughout.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_06_11
//# Complete program: Guide/6-AI-Models-from-Scratch/6.06-Transformers-and-Small-LLMs/6.06.11-generate/Example.cpp
