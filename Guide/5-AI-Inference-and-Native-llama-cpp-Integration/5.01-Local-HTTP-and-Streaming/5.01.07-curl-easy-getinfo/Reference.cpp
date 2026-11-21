//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.07] curl_easy_getinfo
//! ============================================================================
/// Index category: Configure and Execute
/// Header / Library: <curl/curl.h> · CURL::libcurl

//! Signature / Prototype
/// CURLcode curl_easy_getinfo(CURL* handle, CURLINFO info, ...);

//! Definition and cost
/// Extracts typed transfer metadata, such as the HTTP response code. Output argument type depends
/// on the requested info.

//! Parameters, return value and failure states
/// Supply the right output pointer, such as long* for CURLINFO_RESPONSE_CODE.
/// Returns CURLcode and populates the output on success.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_07
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.07-curl-easy-getinfo/Example.cpp
