//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.08] curl_slist_append
//! ============================================================================
/// Index category: Headers and Error Detail
/// Header / Library: <curl/curl.h> · CURL::libcurl

//! Signature / Prototype
/// struct curl_slist* curl_slist_append(struct curl_slist* list, const char* string);

//! Definition and cost
/// Adds a copy of a string to a libcurl list used for headers and similar options.

//! Parameters, return value and failure states
/// Pass the old list or null and a C string. Keep the old pointer until append succeeds.
/// Returns the updated list or null on failure. Existing list ownership remains with the caller.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_08
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.08-curl-slist-append/Example.cpp
