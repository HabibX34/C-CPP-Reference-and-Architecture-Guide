//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.01] std::size_t
//! ============================================================================
/// Index category: Integer Widths and Byte Order
/// Header / Library: <cstddef> · C++ standard library

//! Signature / Prototype
/// // size_t is an implementation-defined unsigned integer type.

//! Definition and cost
/// Can represent the size in bytes of any object the implementation supports. It is the type of
/// sizeof. Unsigned wraparound is defined but can turn an oversized allocation request into a
/// much smaller one.

//! Parameters, return value and failure states
/// Input. Use it for object sizes and buffer extents. Validate conversions from signed counts and
/// external fields.
/// Outcome. Check multiplication and addition before allocating or forming a pointer.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_01
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.01-std-size-t/Example.cpp
