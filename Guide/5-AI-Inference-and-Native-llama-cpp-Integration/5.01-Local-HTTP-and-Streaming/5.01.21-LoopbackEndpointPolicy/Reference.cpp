//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.21] LoopbackEndpointPolicy
//! ============================================================================
/// Index category: Local API and Policy
/// Header / Library: main.cpp · guide HTTP client

//! Signature / Prototype
/// struct LoopbackEndpointPolicy;

//! Definition and cost
/// Builds a fixed loopback URL and keeps proxying and redirect policy explicit.

//! Parameters, return value and failure states
/// Supply a nonzero loopback port in range. Keep scheme and route under program control.
/// Returns the URL or rejects the port. A local endpoint still has a user/process trust boundary.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_21
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.21-LoopbackEndpointPolicy/Example.cpp
