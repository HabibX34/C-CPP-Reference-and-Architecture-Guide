//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.23] llama_sampler_free
//! ============================================================================
/// Index category: Sampling and Generation
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// void llama_sampler_free(struct llama_sampler* smpl);

//! Definition and cost
/// Destroys a sampler or sampler chain with its owned stages.

//! Parameters, return value and failure states
/// Pass the owned sampler after generation stops. Do not separately free transferred stages.
/// Returns void.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_23
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.23-llama-sampler-free/Example.cpp
