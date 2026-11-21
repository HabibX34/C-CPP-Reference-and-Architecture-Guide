//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.05.09] temperature_sample
//! ============================================================================
/// Index category: Sequences and Decoding
/// Header / Library: main.cpp · guide C++20 tokenizer and baseline model

//! Signature / Prototype
/// int temperature_sample(std::span<const double> logits, double temperature, std::mt19937& rng);

//! Definition and cost
/// Samples from the exponential distribution after temperature scaling.

//! Parameters, return value and failure states
/// Use finite logits, a positive temperature and seeded RNG. Use separate greedy logic for
/// temperature zero.
/// Returns a vocabulary index.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_05_09
//# Complete program: Guide/6-AI-Models-from-Scratch/6.05-Language-Models-and-Tokenizers/6.05.09-temperature-sample/Example.cpp
