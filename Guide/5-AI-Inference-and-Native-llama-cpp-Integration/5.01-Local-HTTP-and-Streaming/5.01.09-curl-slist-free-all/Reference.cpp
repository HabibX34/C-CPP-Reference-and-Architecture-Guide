//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.09] curl_slist_free_all
//! ============================================================================
/// Index category: Headers and Error Detail
/// Header / Library: <curl/curl.h> · CURL::libcurl

//! Signature / Prototype
/// void curl_slist_free_all(struct curl_slist* list);

//! Definition and cost
/// Releases all nodes and strings in a libcurl list.

//! Parameters, return value and failure states
/// Pass the list after every handle that borrows it has finished using it.
/// Returns void. Release each list once.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_09
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.09-curl-slist-free-all/Example.cpp
