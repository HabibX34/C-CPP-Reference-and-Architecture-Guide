//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.02] curl_global_cleanup
//! ============================================================================
/// Index category: libcurl Global and Easy Handles
/// Header / Library: <curl/curl.h> · CURL::libcurl

//! Signature / Prototype
/// void curl_global_cleanup(void);

//! Definition and cost
/// Releases a global initialization reference. Library state can be used by active transfers and
/// callbacks.

//! Parameters, return value and failure states
/// Call after all easy handles and transfer threads are done.
/// Returns void. Keep global lifecycle outside per-request objects.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_02
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.02-curl-global-cleanup/Example.cpp
