//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.01] TokenEmbedding
//! ============================================================================
/// Index category: Embedding and Position
/// Header / Library: main.cpp and tape.hpp · guide C++20 decoder-only transformer

//! Signature / Prototype
/// struct TokenEmbedding;

//! Definition and cost
/// Gathers a trainable row from the token embedding matrix. Backpropagated gradients reach the
/// selected rows.

//! Parameters, return value and failure states
/// Supply a valid token ID and the weight span for the configured vocabulary and hidden width.
/// Returns one tape variable per hidden feature.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_06_01
//# Complete program: Guide/6-AI-Models-from-Scratch/6.06-Transformers-and-Small-LLMs/6.06.01-TokenEmbedding/Example.cpp
