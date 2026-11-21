//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.11] llama_tokenize
//! ============================================================================
/// Index category: Prompt and Tokenization
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// int32_t llama_tokenize(const struct llama_vocab* vocab, const char* text, int32_t text_len, llama_token* tokens, int32_t n_tokens_max, bool add_special, bool parse_special);

//! Definition and cost
/// Converts prompt bytes to vocabulary token IDs under the model's tokenizer.

//! Parameters, return value and failure states
/// Pass byte length, output capacity and deliberate special-token policy. Check bounds before
/// converting size_t to int32_t.
/// Returns token count or a negative required capacity under the documented sizing contract.
/// Handle exceptional overflow sentinels separately.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_11
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.11-llama-tokenize/Example.cpp
