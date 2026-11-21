//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.12] llama_token_to_piece
//! ============================================================================
/// Index category: Prompt and Tokenization
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// int32_t llama_token_to_piece(const struct llama_vocab* vocab, llama_token token, char* buf, int32_t length, int32_t lstrip, bool special);

//! Definition and cost
/// Detokenizes one token into raw bytes. A token piece can contain part of a UTF-8 character.

//! Parameters, return value and failure states
/// Pass the vocabulary, token and writable capacity. Use byte framing rather than assuming
/// C-string termination.
/// Returns the byte count or negative required capacity. Assemble complete output before Unicode
/// decoding.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_12
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.12-llama-token-to-piece/Example.cpp
