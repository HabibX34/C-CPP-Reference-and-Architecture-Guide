//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.04] std::endian
//! ============================================================================
/// Index category: Integer Widths and Byte Order
/// Header / Library: <bit> · C++20 standard library

//! Signature / Prototype
/// // Scoped enumeration. The standard specifies relationships among its values.
/// // Enumerators: endian::little, endian::big, endian::native

//! Definition and cost
/// Describes the byte order of scalar types on the target. On a mixed-endian implementation,
/// native can compare unequal to both little and big.

//! Parameters, return value and failure states
/// Input. Compare native with little or big when choosing a representation path.
/// Outcome. Provides compile-time constants. Explicit shifts and masks can encode a wire order
/// regardless of native byte order.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_04
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.04-std-endian/Example.cpp
