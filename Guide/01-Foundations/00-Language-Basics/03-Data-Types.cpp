//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Numeric character text and Boolean types
//! ============================================================================
/// Adapted from UnSorted/1-BP/2-Basic/2-data_types.cpp
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// int has an implementation-defined width with a standard minimum range.
/// float and double are floating-point approximations. Consult numeric_limits for precision.
/// A char is one code unit. A Unicode character can occupy several UTF-8 code units.
/// std::string is declared by <string>. It stores characters and can contain embedded nulls.
/// Single quotes form a character literal. Double quotes form a string literal.

#include <iostream>
#include <limits>
#include <string>

int main() {
    //# Distinct values with explicit types
    const int age = 15;
    const double kilometers_per_hour = 10.01;
    const float meters_per_second = 2.7778f;
    const char classroom = 'A';
    const std::string name = "person";
    const bool student = true;
    const bool teacher = false;

    std::cout << age << '\n'
              << kilometers_per_hour << '\n'
              << meters_per_second << '\n'
              << classroom << '\n'
              << name << '\n'
              << std::boolalpha << student << ' ' << teacher << '\n';
    //! Precision is a property of the implementation and type
    std::cout << "float decimal precision " << std::numeric_limits<float>::digits10
              << "\ndouble decimal precision " << std::numeric_limits<double>::digits10 << '\n';
    return std::cout ? 0 : 1;
}
