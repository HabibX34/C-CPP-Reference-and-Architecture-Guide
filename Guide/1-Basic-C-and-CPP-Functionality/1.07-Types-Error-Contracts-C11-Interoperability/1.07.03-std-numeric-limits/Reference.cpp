//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.03] std::numeric_limits
//! ============================================================================
/// Index category: Integer Widths and Byte Order
/// Header / Library: <limits> · C++ standard library

//! Signature / Prototype
/// template<class T> class numeric_limits;
/// static constexpr T min() noexcept;
/// static constexpr T lowest() noexcept;
/// static constexpr T max() noexcept;

//! Definition and cost
/// Exposes numeric type properties to generic code. For floating point, min is the smallest
/// positive normalized value when applicable. lowest is the finite lower bound for standard
/// arithmetic types.

//! Parameters, return value and failure states
/// Input. Select the type whose range you need. Check is_specialized for types outside the
/// standard specializations.
/// Outcome. Returns constants for compile-time or runtime validation. It does not perform a
/// checked conversion.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_03
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.03-std-numeric-limits/Example.cpp
