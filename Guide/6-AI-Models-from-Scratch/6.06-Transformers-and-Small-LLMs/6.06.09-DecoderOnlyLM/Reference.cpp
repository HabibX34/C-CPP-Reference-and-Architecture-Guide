//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.09] DecoderOnlyLM
//! ============================================================================
/// Index category: Block and Model
/// Header / Library: main.cpp and tape.hpp · guide C++20 decoder-only transformer

//! Signature / Prototype
/// struct DecoderOnlyLM;

//! Definition and cost
/// Maps tokens to logits with embeddings, a causal Transformer block, final normalization and
/// vocabulary projection.

//! Parameters, return value and failure states
/// Use the matching tokenizer IDs. Train on shifted next-token targets and validate on a held-out
/// sequence.
/// Returns vocabulary logits. The example trains all parameters via reverse-mode differentiation.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_06_09
//# Complete program: Guide/6-AI-Models-from-Scratch/6.06-Transformers-and-Small-LLMs/6.06.09-DecoderOnlyLM/Example.cpp
