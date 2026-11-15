//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.08] llama_init_from_model
//! ============================================================================
/// Index category: Context Lifecycle
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// struct llama_context* llama_init_from_model(struct llama_model* model, struct llama_context_params params);

//! Definition and cost
/// Creates an inference context using a live model. A context holds mutable evaluation and
/// sequence state.

//! Parameters, return value and failure states
/// Pass the model and validated limits. Use separate contexts or explicit serialization for
/// independent concurrent work.
/// Returns an owning context or null.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_08
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.08-llama-init-from-model/Example.cpp
