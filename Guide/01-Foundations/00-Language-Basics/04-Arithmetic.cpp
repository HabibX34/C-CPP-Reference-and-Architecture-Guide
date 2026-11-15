//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Arithmetic and mathematical functions
//! ============================================================================
/// Adapted from UnSorted/1-BP/2-Basic/3-operators.c++
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// Integer division truncates toward zero. Remainder applies to integral operands.
/// Division by zero and signed integer overflow violate the arithmetic contract.
/// floor rounds down, ceil rounds up, and round selects the nearest integer with ties away from zero.
/// Use <algorithm> for min and max and <cmath> for the mathematical functions shown.

#include <algorithm>
#include <cmath>
#include <iostream>

int main() {
    const int value = 10;
    const int divisor = 4;
    //# Built-in arithmetic on bounded example values
    std::cout << value + divisor << ' ' << value - divisor << ' ' << value * divisor << ' '
              << value / divisor << ' ' << value % divisor << '\n';

    const double x = 10.0;
    const double y = 5.0;
    const double fraction = -10.24;
    //# Overloads use the argument types
    std::cout << std::max(x, y) << ' ' << std::min(x, y) << '\n'
              << std::pow(x, 2.0) << ' ' << std::sqrt(4.0) << '\n'
              << std::abs(-4) << '\n'
              << std::floor(fraction) << ' ' << std::ceil(fraction) << ' ' << std::round(fraction)
              << '\n';
    return std::cout ? 0 : 1;
}
