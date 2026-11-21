//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.12] CURLOPT_XFERINFOFUNCTION
//! ============================================================================
/// Index category: Callbacks and Cancellation
/// Header / Library: <curl/curl.h> · CURL::libcurl

//! Signature / Prototype
/// int callback(void* userdata, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow);

//! Definition and cost
/// Receives progress updates and can request cancellation. Totals can be unknown.

//! Parameters, return value and failure states
/// Set CURLOPT_NOPROGRESS to 0L and the progress userdata. Keep callback work short.
/// Return zero to continue or nonzero to abort, typically yielding CURLE_ABORTED_BY_CALLBACK.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_12
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.12-CURLOPT-XFERINFOFUNCTION/Example.cpp
