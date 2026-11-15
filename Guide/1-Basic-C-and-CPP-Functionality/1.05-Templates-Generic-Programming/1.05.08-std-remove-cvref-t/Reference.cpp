//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.08] std::remove_cvref_t
//! ============================================================================
/// Index category: Concepts and Type Traits
/// Header / Library: <type_traits> · C++20 standard library

//! Signature / Prototype
/// template<class T> using remove_cvref_t = typename remove_cvref<T>::type;

//! Definition and cost
/// Removes a reference, then top-level const and volatile qualification. It preserves array and
/// function types instead of applying by-value decay.

//! Parameters, return value and failure states
/// Input. Pass any type T.
/// Outcome. Produces a type alias at compile time and performs no runtime operation.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_08
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.08-std-remove-cvref-t/Example.cpp
