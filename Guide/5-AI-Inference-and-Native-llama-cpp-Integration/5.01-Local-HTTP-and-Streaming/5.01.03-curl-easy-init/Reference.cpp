//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.03] curl_easy_init
//! ============================================================================
/// Index category: libcurl Global and Easy Handles
/// Header / Library: <curl/curl.h> · CURL::libcurl

//! Signature / Prototype
/// CURL* curl_easy_init(void);

//! Definition and cost
/// Creates a configurable easy handle for one sequential transfer context.

//! Parameters, return value and failure states
/// Call after global initialization. Give the handle one active owner at a time.
/// Returns a handle or null. Clean it up even after a transfer fails.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_03
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.03-curl-easy-init/Example.cpp
