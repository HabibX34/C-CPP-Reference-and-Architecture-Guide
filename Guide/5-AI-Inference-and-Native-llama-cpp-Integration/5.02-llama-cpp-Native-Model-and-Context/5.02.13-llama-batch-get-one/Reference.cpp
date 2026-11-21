//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.13] llama_batch_get_one
//! ============================================================================
/// Index category: Batch and Decode
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// struct llama_batch llama_batch_get_one(llama_token* tokens, int32_t n_tokens);

//! Definition and cost
/// Builds a borrowed single-sequence batch view over token IDs for the simple decode loop.

//! Parameters, return value and failure states
/// Pass live token storage and a valid count no larger than the configured batch. Keep it valid
/// through decode.
/// Returns a batch by value. It does not own the supplied token array.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_13
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.13-llama-batch-get-one/Example.cpp
