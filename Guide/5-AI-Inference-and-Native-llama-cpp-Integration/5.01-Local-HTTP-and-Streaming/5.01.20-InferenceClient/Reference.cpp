//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.20] InferenceClient
//! ============================================================================
/// Index category: Local API and Policy
/// Header / Library: main.cpp · guide HTTP client

//! Signature / Prototype
/// struct InferenceClient;

//! Definition and cost
/// Runs a loopback HTTP POST, frames streaming data and enforces transport, body and request
/// budgets.

//! Parameters, return value and failure states
/// Pass a validated endpoint, request and cancellation token. Keep it off a GUI thread.
/// Returns assembled text after HTTP and stream checks. Distinguishes cancellation, transport
/// failure and invalid data.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_20
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.20-InferenceClient/Example.cpp
