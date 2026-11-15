//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.09] llama_free
//! ============================================================================
/// Index category: Context Lifecycle
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// void llama_free(struct llama_context* ctx);

//! Definition and cost
/// Destroys context-owned evaluation resources.

//! Parameters, return value and failure states
/// Pass the owned context after decode and callbacks are quiescent. Keep the model alive through
/// this call.
/// Returns void.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_09
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.09-llama-free/Example.cpp
