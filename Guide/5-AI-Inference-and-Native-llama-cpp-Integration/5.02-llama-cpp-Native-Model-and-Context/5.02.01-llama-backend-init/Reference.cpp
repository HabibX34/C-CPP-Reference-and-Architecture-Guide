//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.01] llama_backend_init
//! ============================================================================
/// Index category: Backend and Defaults
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// void llama_backend_init(void);

//! Definition and cost
/// Initializes backend support used by the process-wide llama runtime.

//! Parameters, return value and failure states
/// Call before model and context creation. Keep global init/cleanup outside per-token work.
/// Returns void. Backend-specific load failures surface through subsequent operations.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_01
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.01-llama-backend-init/Example.cpp
