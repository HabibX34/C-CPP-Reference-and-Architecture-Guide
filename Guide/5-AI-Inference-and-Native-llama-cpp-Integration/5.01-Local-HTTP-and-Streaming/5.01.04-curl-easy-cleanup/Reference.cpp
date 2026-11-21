//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.04] curl_easy_cleanup
//! ============================================================================
/// Index category: libcurl Global and Easy Handles
/// Header / Library: <curl/curl.h> · CURL::libcurl

//! Signature / Prototype
/// void curl_easy_cleanup(CURL* handle);

//! Definition and cost
/// Releases an easy handle and its resources. Protocol teardown can interact with callbacks as
/// documented.

//! Parameters, return value and failure states
/// Pass the owned inactive handle. Keep callback context and option-owned resources alive until
/// cleanup.
/// Returns void. The handle becomes invalid.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_04
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.04-curl-easy-cleanup/Example.cpp
