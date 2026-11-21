//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.16] json::parse
//! ============================================================================
/// Index category: Typed JSON and Serialization
/// Header / Library: <nlohmann/json.hpp> · nlohmann_json::nlohmann_json

//! Signature / Prototype
/// template<class InputType> static basic_json parse(InputType&& i, parser_callback_t cb = nullptr, bool allow_exceptions = true, bool ignore_comments = false);

//! Definition and cost
/// Parses a complete JSON value. The shown overload is pinned to nlohmann/json 3.11.3.

//! Parameters, return value and failure states
/// Pass the entire framed data event. Set an explicit error policy for malformed content.
/// Returns JSON. With exceptions disabled, malformed input can yield a discarded value.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_16
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.16-json-parse/Example.cpp
