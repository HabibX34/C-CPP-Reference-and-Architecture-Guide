//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.02] std::end
//! ============================================================================
/// Index category: Iterator Access and Movement
/// Header / Library: <iterator> · C++ standard library

//! Signature / Prototype
/// template<class C> constexpr auto end(C& c) -> decltype(c.end());
/// template<class C> constexpr auto end(const C& c) -> decltype(c.end());
/// template<class T, size_t N> constexpr T* end(T (&array)[N]) noexcept;

//! Definition and cost
/// Obtains the past-the-end iterator or pointer. The sentinel is useful for stopping and for
/// valid subtraction on supported iterator categories.

//! Parameters, return value and failure states
/// Input. Provide a compatible container or a bounded built-in array.
/// Outcome. The result denotes the range boundary. Dereferencing it is invalid.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_02
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.02-std-end/Example.cpp
