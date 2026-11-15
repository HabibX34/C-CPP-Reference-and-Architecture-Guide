//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.19] llama_sampler_init_top_k
//! ============================================================================
/// Index category: Sampler Steps and Cleanup
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// struct llama_sampler* llama_sampler_init_top_k(int32_t k);

//! Definition and cost
/// Constructs a stage that limits candidates to the highest-ranked tokens.

//! Parameters, return value and failure states
/// Choose a positive k for the shown filter. Ensure the configured chain retains at least one
/// candidate.
/// Returns a sampler. Transfer ownership to the chain or release it explicitly.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_19
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.19-llama-sampler-init-top-k/Example.cpp
