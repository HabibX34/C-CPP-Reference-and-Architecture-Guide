//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.05] llama_model_get_vocab
//! ============================================================================
/// Index category: Model and Vocabulary
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// const struct llama_vocab* llama_model_get_vocab(const struct llama_model* model);

//! Definition and cost
/// Borrows the vocabulary and tokenizer metadata from a loaded model.

//! Parameters, return value and failure states
/// Pass a live model and keep it alive during tokenization, sampling and detokenization.
/// Returns a borrowed vocabulary pointer.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_05
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.05-llama-model-get-vocab/Example.cpp
