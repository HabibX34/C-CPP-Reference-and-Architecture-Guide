//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.05] curl_easy_setopt
//! ============================================================================
/// Index category: Configure and Execute
/// Header / Library: <curl/curl.h> · CURL::libcurl

//! Signature / Prototype
/// CURLcode curl_easy_setopt(CURL* handle, CURLoption option, ...);

//! Definition and cost
/// Configures an option using an option-dependent variadic argument type. Some options copy data
/// and others borrow it.

//! Parameters, return value and failure states
/// Pass exactly the documented type and keep borrowed pointers valid through use. Check every
/// option result.
/// Returns CURLE_OK or a CURLcode. A successful set does not guarantee successful transfer.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_05
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.05-curl-easy-setopt/Example.cpp
