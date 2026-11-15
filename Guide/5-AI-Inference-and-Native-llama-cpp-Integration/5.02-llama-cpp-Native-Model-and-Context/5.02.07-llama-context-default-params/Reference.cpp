//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.07] llama_context_default_params
//! ============================================================================
/// Index category: Context Lifecycle
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// struct llama_context_params llama_context_default_params(void);

//! Definition and cost
/// Returns default context configuration, including batching and memory policy.

//! Parameters, return value and failure states
/// Set context length, batch length and applicable thread/device configuration for the selected
/// workload.
/// Returns a structure by value. Defaults are release-specific.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_07
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.07-llama-context-default-params/Example.cpp
