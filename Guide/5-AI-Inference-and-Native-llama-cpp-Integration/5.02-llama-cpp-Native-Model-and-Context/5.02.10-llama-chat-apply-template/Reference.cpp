//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.10] llama_chat_apply_template
//! ============================================================================
/// Index category: Prompt and Tokenization
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// int32_t llama_chat_apply_template(const char* tmpl, const struct llama_chat_message* chat, size_t n_msg, bool add_ass, char* buf, int32_t length);

//! Definition and cost
/// Renders role/content messages with a supported chat template. The template is separate from
/// tokenization.

//! Parameters, return value and failure states
/// Pass a supported template, message array and optional output buffer. Request the assistant
/// prefix when starting generation.
/// Returns the formatted size or a negative result for an unsupported or invalid template. Resize
/// when the returned size exceeds capacity.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_10
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.10-llama-chat-apply-template/Example.cpp
