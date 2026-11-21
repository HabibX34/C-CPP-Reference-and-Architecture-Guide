//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.14] llama_decode
//! ============================================================================
/// Index category: Batch and Decode
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// int32_t llama_decode(struct llama_context* ctx, struct llama_batch batch);

//! Definition and cost
/// Evaluates a batch, advances sequence state and exposes logits for configured output tokens.

//! Parameters, return value and failure states
/// Pass a live context and a consistent batch. Respect context and KV capacity.
/// Zero indicates success. Nonzero decode status needs handling under the pinned version's
/// recovery contract.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_14
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.14-llama-decode/Example.cpp
