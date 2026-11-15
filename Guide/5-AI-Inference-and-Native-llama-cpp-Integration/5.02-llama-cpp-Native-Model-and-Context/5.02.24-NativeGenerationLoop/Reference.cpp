//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.24] NativeGenerationLoop
//! ============================================================================
/// Index category: Sampling and Generation
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// struct NativeGenerationLoop;

//! Definition and cost
/// Formats chat, tokenizes, decodes the prompt, then samples and decodes one token per step under
/// explicit limits.

//! Parameters, return value and failure states
/// Provide a pinned GGUF model, trusted prompt and bounded generation settings. Stop on EOG,
/// budget or cancellation.
/// Returns the assembled bytes or reports unsupported template, sizing or decode failure.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_24
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.24-NativeGenerationLoop/Example.cpp
