//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.19] std::variant
//! ============================================================================
/// Index category: Optional Values, Alternatives and Errors
/// Header / Library: <variant> · C++17 standard library

//! Signature / Prototype
/// template<class... Types> class variant;
/// constexpr size_t index() const noexcept;
/// constexpr bool valueless_by_exception() const noexcept;

//! Definition and cost
/// Owns a tagged alternative in its own storage. Some throwing operations that change
/// alternatives can leave it valueless. Assignment and visitation obey the requirements of the
/// selected alternatives.

//! Parameters, return value and failure states
/// Input. Supply alternative types and a value or explicit in-place alternative selection.
/// Outcome. index returns the active alternative or variant_npos if valueless. Use a checked
/// access or visit when the tag is not already established.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_19
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.19-std-variant/Example.cpp
