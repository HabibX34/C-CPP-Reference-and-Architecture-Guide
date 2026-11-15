//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Function overloads
//! ============================================================================
/// Adapted from UnSorted/1-BP/4-Functions/5-Functions_overloaded.cpp
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// Overloads share a name and differ in parameter lists.
/// The compiler selects a viable best match using the arguments and conversion rules.
/// A return type alone cannot distinguish otherwise identical function overloads.

#include <iostream>

constexpr int sum() {
    return 0;
}
constexpr int sum(int a) {
    return a;
}
constexpr int sum(int a, int b) {
    return a + b;
}
constexpr int sum(int a, int b, int c) {
    return a + b + c;
}
constexpr int sum(int a, int b, int c, int d) {
    return a + b + c + d;
}
constexpr int sum(int a, int b, int c, int d, int e) {
    return a + b + c + d + e;
}

int main() {
    //# Each argument count selects a different overload
    static_assert(sum() == 0);
    static_assert(sum(2) == 2);
    static_assert(sum(2, 3) == 5);
    static_assert(sum(2, 3, 5) == 10);
    std::cout << sum(2, 3, 5, 6) << ' ' << sum(2, 3, 5, 6, 7) << '\n';
    return sum(2, 3, 5, 6, 7) == 23 ? 0 : 1;
}
