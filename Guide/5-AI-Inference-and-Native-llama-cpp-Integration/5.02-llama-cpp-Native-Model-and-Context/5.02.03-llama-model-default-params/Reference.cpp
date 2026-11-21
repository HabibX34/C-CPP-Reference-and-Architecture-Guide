//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.03] llama_model_default_params
//! ============================================================================
/// Index category: Backend and Defaults
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// struct llama_model_params llama_model_default_params(void);

//! Definition and cost
/// Returns a default model-loading configuration. It includes device/offload and file-loading
/// policy fields.

//! Parameters, return value and failure states
/// Take the returned value and set required fields explicitly. In the example n_gpu_layers is
/// zero for CPU reference execution.
/// Returns the parameter structure by value. Field availability depends on the pinned header.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_03
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.03-llama-model-default-params/Example.cpp
