//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.06] llama_model_free
//! ============================================================================
/// Index category: Model and Vocabulary
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// void llama_model_free(struct llama_model* model);

//! Definition and cost
/// Releases the model and model-owned resources.

//! Parameters, return value and failure states
/// Destroy dependent contexts first. Release the model exactly once.
/// Returns void. The vocabulary and other borrowed model pointers are invalid afterward.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_06
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.06-llama-model-free/Example.cpp
