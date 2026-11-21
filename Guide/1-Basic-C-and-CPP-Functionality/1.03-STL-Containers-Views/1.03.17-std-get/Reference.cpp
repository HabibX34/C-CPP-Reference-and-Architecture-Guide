//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.17] std::get
//! ============================================================================
/// Index category: Product Types
/// Header / Library: <tuple> · C++ standard library. Selected tuple overloads.

//! Signature / Prototype
/// template<size_t I, class... Types>
///   constexpr tuple_element_t<I, tuple<Types...>>&
///     get(tuple<Types...>& t) noexcept;
/// template<size_t I, class... Types>
///   constexpr const tuple_element_t<I, tuple<Types...>>&
///     get(const tuple<Types...>& t) noexcept;

//! Definition and cost
/// Selects a tuple element at compile time. These lvalue overloads preserve reference access and
/// const qualification according to the element type. Other families, such as variant, have
/// different error contracts.

//! Parameters, return value and failure states
/// Input. Provide an in-range compile-time index and a tuple. The by-type forms require exactly
/// one matching element type.
/// Outcome. Returns a reference into the tuple. An invalid index makes the program ill-formed.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_17
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.17-std-get/Example.cpp
