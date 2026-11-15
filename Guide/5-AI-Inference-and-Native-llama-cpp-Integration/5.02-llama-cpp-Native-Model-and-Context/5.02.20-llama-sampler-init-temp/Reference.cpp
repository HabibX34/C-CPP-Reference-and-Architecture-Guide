//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.20] llama_sampler_init_temp
//! ============================================================================
/// Index category: Sampler Steps and Cleanup
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// struct llama_sampler* llama_sampler_init_temp(float t);

//! Definition and cost
/// Constructs a stage that adjusts the logits with temperature before distribution sampling.

//! Parameters, return value and failure states
/// Pass a finite positive temperature for stochastic decoding. Validate user configuration before
/// using it.
/// Returns an owning sampler stage.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_20
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.20-llama-sampler-init-temp/Example.cpp
