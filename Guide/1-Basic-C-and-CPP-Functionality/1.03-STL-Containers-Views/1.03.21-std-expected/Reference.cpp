//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.21] std::expected
//! ============================================================================
/// Index category: Optional Values, Alternatives and Errors
/// Header / Library: <expected> · C++23 standard library

//! Signature / Prototype
/// template<class T, class E> class expected;
/// constexpr explicit operator bool() const noexcept;
/// constexpr T& value() &;
/// constexpr E& error() & noexcept;

//! Definition and cost
/// Represents a value or a typed error. The wrapper stores its active alternative directly. A
/// void value type can represent success without a payload.

//! Parameters, return value and failure states
/// Input. Construct a value on success or use unexpected to supply the error. Read error only in
/// the error state.
/// Outcome. Conversion to bool tests for a value. value throws bad_expected_access<E> on an error
/// for the shown applicable overload.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_21
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.21-std-expected/Example.cpp
