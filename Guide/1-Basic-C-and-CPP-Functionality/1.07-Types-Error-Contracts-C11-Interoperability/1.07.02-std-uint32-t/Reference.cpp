//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.02] std::uint32_t
//! ============================================================================
/// Index category: Integer Widths and Byte Order
/// Header / Library: <cstdint> · C++11 standard library. Available where the exact-width type
/// exists.

//! Signature / Prototype
/// // uint32_t is an unsigned integer type with exactly 32 bits and no padding.

//! Definition and cost
/// Represents a fixed-width unsigned value when the implementation provides that type. The width
/// can express a protocol field or bit mask. Its in-memory byte order still depends on the
/// target.

//! Parameters, return value and failure states
/// Input. Validate external numeric values before narrowing. Use explicit shifts and masks for
/// wire encoding.
/// Outcome. The type can store values from zero through 2^32 minus one. The usual arithmetic
/// conversions still apply to expressions.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_02
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.02-std-uint32-t/Example.cpp
