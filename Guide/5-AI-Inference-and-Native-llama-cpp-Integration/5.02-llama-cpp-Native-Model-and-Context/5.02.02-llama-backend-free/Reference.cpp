//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.02] llama_backend_free
//! ============================================================================
/// Index category: Backend and Defaults
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// void llama_backend_free(void);

//! Definition and cost
/// Shuts down backend state after inference objects are released.

//! Parameters, return value and failure states
/// Call after all contexts, models and samplers have finished.
/// Returns void.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_02
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.02-llama-backend-free/Example.cpp
