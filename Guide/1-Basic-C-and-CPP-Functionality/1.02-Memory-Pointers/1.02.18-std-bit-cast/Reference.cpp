//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.18] std::bit_cast
//! ============================================================================
/// Index category: Byte Operations and Representation
/// Header / Library: <bit> · C++20 standard library

//! Signature / Prototype
/// template<class To, class From>
///   constexpr To bit_cast(const From& from) noexcept;

//! Definition and cost
/// Produces a new value from the source object's representation. The two types must have equal
/// size and be trivially copyable. The source bits must satisfy the destination's representation
/// and lifetime rules. Byte order remains native.

//! Parameters, return value and failure states
/// Input. Supply the source and an explicit destination type. Check assumptions about padding,
/// endian order and representation validity at format boundaries.
/// Outcome. Returns by value with no reference alias. Constant evaluation is available when
/// additional type restrictions are met.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_18
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.18-std-bit-cast/Example.cpp
