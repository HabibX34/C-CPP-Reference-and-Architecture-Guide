//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.15] llama_vocab_is_eog
//! ============================================================================
/// Index category: Batch and Decode
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// bool llama_vocab_is_eog(const struct llama_vocab* vocab, llama_token token);

//! Definition and cost
/// Tests whether the vocabulary marks a token as end-of-generation. A model can have more than
/// one stop token.

//! Parameters, return value and failure states
/// Use the same vocabulary that produced the sampled token.
/// Returns bool. Stop before emitting an end-of-generation token.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_15
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.15-llama-vocab-is-eog/Example.cpp
