//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.18] ChatCompletionRequest
//! ============================================================================
/// Index category: Local API and Policy
/// Header / Library: main.cpp · guide HTTP client

//! Signature / Prototype
/// struct ChatCompletionRequest;

//! Definition and cost
/// Owns model ID, prompt and generation budget and renders a JSON request for the local chat API.

//! Parameters, return value and failure states
/// Supply bounded model and prompt strings and a positive token cap. Keep chat roles explicit.
/// Returns the serialized payload or throws validation or allocation errors.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_18
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.18-ChatCompletionRequest/Example.cpp
