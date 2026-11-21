//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Generic functions and mixed argument types
//! ============================================================================
/// Adapted from UnSorted/1-BP/4-Functions/10-templates.cpp
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// One deduced template type can require both arguments to have the same type.
/// Separate template parameters allow different argument types when the expression is valid.
/// The mixed example selects an explicit common value type for its result.
/// Returning by value avoids returning a reference to a temporary or converted operand.

#include <concepts>
#include <iostream>
#include <type_traits>

template <class T>
    requires std::totally_ordered<T>
constexpr T maximum(T x, T y) {
    return x < y ? y : x;
}

template <class A, class B>
    requires(std::integral<A> || std::floating_point<A>) &&
            (std::integral<B> || std::floating_point<B>)
constexpr auto minimum(A x, B y) -> std::common_type_t<A, B> {
    using Result = std::common_type_t<A, B>;
    const Result first = static_cast<Result>(x);
    const Result second = static_cast<Result>(y);
    return first < second ? first : second;
}

int main() {
    //# Same-type deduction
    static_assert(maximum(2, 6) == 6);
    static_assert(maximum('D', 'B') == 'D');

    //# Mixed arguments produce a double value here
    static_assert(std::is_same_v<decltype(minimum(5, 6.2)), double>);
    std::cout << maximum(2.4, 1.3) << ' ' << minimum(7, 3.5) << '\n';
    return minimum(7, 3.5) == 3.5 ? 0 : 1;
}
