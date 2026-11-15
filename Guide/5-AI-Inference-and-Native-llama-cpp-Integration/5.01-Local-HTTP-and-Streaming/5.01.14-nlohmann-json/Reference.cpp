//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.14] nlohmann::json
//! ============================================================================
/// Index category: Typed JSON and Serialization
/// Header / Library: <nlohmann/json.hpp> · nlohmann_json::nlohmann_json

//! Signature / Prototype
/// using json = basic_json<>;

//! Definition and cost
/// A dynamically typed JSON value tree. Object keys, strings and containers can allocate.

//! Parameters, return value and failure states
/// Build a typed request at the application boundary and validate untrusted response types before
/// extraction.
/// Construction, parsing and access can throw JSON or allocation errors. Do not infer zero
/// allocation from move semantics.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_14
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.14-nlohmann-json/Example.cpp
