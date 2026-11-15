//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.22] llama_sampler_sample
//! ============================================================================
/// Index category: Sampling and Generation
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// llama_token llama_sampler_sample(struct llama_sampler* smpl, struct llama_context* ctx, int32_t idx);

//! Definition and cost
/// Samples from a selected logits row and accepts the token into sampler state according to the
/// helper contract.

//! Parameters, return value and failure states
/// Pass a live sampler and context after successful decode. Use -1 for the final available logits
/// in this loop.
/// Returns the selected token. Do not accept it a second time when using this helper.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_22
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.22-llama-sampler-sample/Example.cpp
