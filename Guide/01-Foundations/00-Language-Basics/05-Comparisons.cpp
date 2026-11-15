//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Comparisons and ordering
//! ============================================================================
/// Adapted from UnSorted/1-BP/2-Basic/4-combining_operators.Cc
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// Equality and relational expressions normally produce bool.
/// std::string compares its characters. Comparing two raw pointers to literals compares addresses.
/// The C++20 spaceship operator gives an ordering result for types that support it.

#include <compare>
#include <iostream>
#include <string>

int main() {
    const int first = 10;
    const int second = 4;
    //# The six common comparisons
    std::cout << std::boolalpha << (first == second) << ' ' << (first != second) << '\n'
              << (first < second) << ' ' << (first <= second) << '\n'
              << (first > second) << ' ' << (first >= second) << '\n';
    const auto order = first <=> second;
    const std::string left = "alpha";
    const std::string right = "beta";
    std::cout << (order > 0) << ' ' << (left < right) << '\n';
    return order > 0 && left < right ? 0 : 1;
}
