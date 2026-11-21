//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.09] std::is_trivially_copyable_v
//! ============================================================================
/// Index category: Concepts and Type Traits
/// Header / Library: <type_traits> · C++17 variable template for a C++11 trait

//! Signature / Prototype
/// template<class T>
///   inline constexpr bool is_trivially_copyable_v = is_trivially_copyable<T>::value;

//! Definition and cost
/// Reports whether T belongs to the trivially copyable category. That property supports certain
/// byte-copy operations under the language's object-representation rules. Padding, endian order
/// and format compatibility remain separate.

//! Parameters, return value and failure states
/// Input. Use a type whose remove_all_extents result is complete or cv void, as required by the
/// trait.
/// Outcome. Produces a compile-time bool. The trait is not a serialization schema or a proof of
/// stable ABI.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_09
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.09-std-is-trivially-copyable-v/Example.cpp
