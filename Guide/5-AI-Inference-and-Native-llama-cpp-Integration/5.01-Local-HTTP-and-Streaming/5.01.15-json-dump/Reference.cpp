//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.15] json::dump
//! ============================================================================
/// Index category: Typed JSON and Serialization
/// Header / Library: <nlohmann/json.hpp> · nlohmann_json::nlohmann_json

//! Signature / Prototype
/// string_t dump(int indent = -1, char indent_char = ' ', bool ensure_ascii = false, error_handler_t error_handler = error_handler_t::strict) const;

//! Definition and cost
/// Serializes the JSON value to an owned string. Compact formatting minimizes serialized
/// characters.

//! Parameters, return value and failure states
/// Select indentation and UTF-8 error policy. Hold the returned buffer through the curl transfer.
/// Returns a string. Invalid UTF-8 can throw under strict policy. Serialization can allocate.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_15
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.15-json-dump/Example.cpp
