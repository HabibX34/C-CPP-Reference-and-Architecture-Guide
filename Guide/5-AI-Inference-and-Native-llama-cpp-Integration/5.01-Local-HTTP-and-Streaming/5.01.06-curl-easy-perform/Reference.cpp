//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.06] curl_easy_perform
//! ============================================================================
/// Index category: Configure and Execute
/// Header / Library: <curl/curl.h> · CURL::libcurl

//! Signature / Prototype
/// CURLcode curl_easy_perform(CURL* handle);

//! Definition and cost
/// Runs the configured transfer synchronously on the calling thread. Streaming callbacks can
/// execute many times.

//! Parameters, return value and failure states
/// Use a fully configured easy handle. Put blocking inference I/O on a worker when serving a GUI.
/// Returns the transport result. Check the HTTP status separately.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_06
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.06-curl-easy-perform/Example.cpp
