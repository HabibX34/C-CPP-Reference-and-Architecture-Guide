//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.21] llama_sampler_init_dist
//! ============================================================================
/// Index category: Sampler Steps and Cleanup
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// struct llama_sampler* llama_sampler_init_dist(uint32_t seed);

//! Definition and cost
/// Constructs the final stochastic selection stage with the supplied seed.

//! Parameters, return value and failure states
/// Place it after filtering and temperature stages. Use a fixed seed for local reproducibility
/// within a pinned setup.
/// Returns an owning stage. Equal seeds across backends do not establish identical floating-point
/// results.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_21
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.21-llama-sampler-init-dist/Example.cpp
