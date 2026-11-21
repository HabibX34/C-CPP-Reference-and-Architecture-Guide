//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.01] std::begin
//! ============================================================================
/// Index category: Iterator Access and Movement
/// Header / Library: <iterator> · C++ standard library

//! Signature / Prototype
/// template<class C> constexpr auto begin(C& c) -> decltype(c.begin());
/// template<class C> constexpr auto begin(const C& c) -> decltype(c.begin());
/// template<class T, size_t N> constexpr T* begin(T (&array)[N]) noexcept;

//! Definition and cost
/// Obtains the first iterator or array pointer. The shown container overloads delegate to the
/// matching begin member and preserve constness.

//! Parameters, return value and failure states
/// Input. Provide a compatible container or a bounded built-in array.
/// Outcome. The result equals end for an empty container. Dereference only when the range
/// contains an element.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_01
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.01-std-begin/Example.cpp
