//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.01] curl_global_init
//! ============================================================================
/// Index category: libcurl Global and Easy Handles
/// Header / Library: <curl/curl.h> · CURL::libcurl

//! Signature / Prototype
/// CURLcode curl_global_init(long flags);

//! Definition and cost
/// Initializes process-wide libcurl state and selected global dependencies.

//! Parameters, return value and failure states
/// Call with CURL_GLOBAL_DEFAULT before creating easy handles and before worker startup in this
/// example.
/// Returns CURLE_OK or an error. Balance each successful global initialization with cleanup.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_01
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.01-curl-global-init/Example.cpp
