//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.11] CURLOPT_WRITEFUNCTION
//! ============================================================================
/// Index category: Callbacks and Cancellation
/// Header / Library: <curl/curl.h> · CURL::libcurl

//! Signature / Prototype
/// size_t callback(char* ptr, size_t size, size_t nmemb, void* userdata);

//! Definition and cost
/// Supplies arbitrary chunks of response bytes. Chunk boundaries can split UTF-8, lines and JSON
/// objects.

//! Parameters, return value and failure states
/// Set the callback and CURLOPT_WRITEDATA. Treat its input as a bounded byte range. Catch all C++
/// exceptions before returning to libcurl.
/// Return exactly size*nmemb to accept the data or a short result to abort. Parse full SSE events
/// after framing.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_11
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.11-CURLOPT-WRITEFUNCTION/Example.cpp
