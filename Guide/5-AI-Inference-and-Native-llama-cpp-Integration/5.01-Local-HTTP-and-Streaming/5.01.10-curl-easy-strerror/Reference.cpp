//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.10] curl_easy_strerror
//! ============================================================================
/// Index category: Headers and Error Detail
/// Header / Library: <curl/curl.h> · CURL::libcurl

//! Signature / Prototype
/// const char* curl_easy_strerror(CURLcode errornum);

//! Definition and cost
/// Maps a libcurl result to diagnostic text. Transfer-specific context can also be recorded
/// through an error buffer.

//! Parameters, return value and failure states
/// Pass the CURLcode from the failed operation.
/// Returns borrowed text. Do not free it.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_10
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.10-curl-easy-strerror/Example.cpp
