//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Inline definitions and lambda expressions
//! ============================================================================
/// Adapted from UnSorted/1-BP/4-Functions/11-line.cpp
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// inline allows equivalent definitions across translation units under the ODR rules.
/// It does not require the compiler to substitute a body at a call site.
/// Optimization can inline a function without the inline keyword and can decline an inline call.
/// A lambda creates a closure object. Capture ownership and borrowed lifetimes deliberately.

#include <algorithm>
#include <array>
#include <iostream>

inline int sum(int first, int second) {
    return first + second;
}

int main() {
    //# A simple named function
    std::cout << sum(2, 5) << '\n';

    //# Capture a configuration value into the closure
    const int factor = 3;
    const auto scale = [factor](int value) { return value * factor; };
    std::array values{3, 1, 2};
    std::ranges::sort(values, [](int a, int b) { return a < b; });
    return sum(2, 5) == 7 && scale(4) == 12 && values == std::array{1, 2, 3} ? 0 : 1;
}
