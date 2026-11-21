//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.17] json::get
//! ============================================================================
/// Index category: Typed JSON and Serialization
/// Header / Library: <nlohmann/json.hpp> · nlohmann_json::nlohmann_json

//! Signature / Prototype
/// template<class ValueTypeCV, class ValueType = detail::uncvref_t<ValueTypeCV>> constexpr auto get() const noexcept(noexcept(std::declval<const basic_json_t&>().template get_impl<ValueType>(detail::priority_tag<4>{}))) -> decltype(std::declval<const basic_json_t&>().template get_impl<ValueType>(detail::priority_tag<4>{}));

//! Definition and cost
/// Converts the value using the requested JSON serializer path. The pinned declaration uses
/// internal overload resolution.

//! Parameters, return value and failure states
/// Request a supported C++ type after validating JSON kind and any numerical range.
/// Returns a value of the selected type. Type errors can throw when conversion does not match the
/// JSON value.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_17
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.17-json-get/Example.cpp
