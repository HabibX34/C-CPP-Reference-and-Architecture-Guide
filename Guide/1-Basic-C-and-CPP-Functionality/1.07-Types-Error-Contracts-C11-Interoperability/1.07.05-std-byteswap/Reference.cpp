//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.05] std::byteswap
//! ============================================================================
/// Index category: Integer Widths and Byte Order
/// Header / Library: <bit> · C++23 standard library

//! Signature / Prototype
/// template<class T> constexpr T byteswap(T value) noexcept;

//! Definition and cost
/// Returns an integral value with its object representation's bytes reversed. The type must have
/// no padding bits. A compiler may implement this with a target instruction.

//! Parameters, return value and failure states
/// Input. Supply an integral type satisfying the representation requirement. Choose explicitly
/// when swapping is necessary.
/// Outcome. Returns the same integral type by value. A swap is a representation transformation
/// and does not itself detect the target's endianness.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_05
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.05-std-byteswap/Example.cpp
