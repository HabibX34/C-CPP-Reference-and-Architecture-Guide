//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.04] llama_model_load_from_file
//! ============================================================================
/// Index category: Model and Vocabulary
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// struct llama_model* llama_model_load_from_file(const char* path_model, struct llama_model_params params);

//! Definition and cost
/// Loads or maps a GGUF model and initializes its tensors under the configured backend policy.

//! Parameters, return value and failure states
/// Pass a path encoded as required by the build and a valid configuration. Check model provenance
/// and available memory.
/// Returns an owning model pointer or null.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_04
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.04-llama-model-load-from-file/Example.cpp
