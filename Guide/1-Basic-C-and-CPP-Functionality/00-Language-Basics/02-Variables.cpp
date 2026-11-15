//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Variables const and type deduction
//! ============================================================================
/// Adapted from UnSorted/1-BP/2-Basic/1-Variables.cPP
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// A declaration gives a name a type and a scope. Prefer initialization at declaration.
/// An ASCII identifier can use letters, digits and underscores but cannot begin with a digit.
/// Keywords and reserved identifiers are unavailable. Local names can hide outer names.
/// const prevents assignment through this object. constexpr also requires a constant initializer.
/// auto deduces a type from the initializer. A string literal deduces a pointer here.

#include <iostream>
#include <string>
#include <type_traits>

int main() {
    //! Initialize values before reading them
    std::string name = "person";
    bool student = true;
    int age{}; // Value-initialized to zero, then deliberately assigned.
    age = 17;

    //# Constants and deduced types
    constexpr double pi = 3.141592653589793;
    const int days_per_week = 7;
    auto count = 10;
    auto greeting = "HI";
    auto ready = true;
    static_assert(std::is_same_v<decltype(count), int>);
    static_assert(std::is_same_v<decltype(greeting), const char *>);

    //# Multiple declarations are legal. Separate names can still be clearer.
    int first = 1, second = 2, third = 3;
    const char a = 'A', b = 'B', c = 'C';
    std::cout << name << ' ' << std::boolalpha << student << ' ' << age << '\n'
              << pi << ' ' << days_per_week << '\n'
              << count << ' ' << greeting << ' ' << ready << '\n'
              << first << ' ' << second << ' ' << third << '\n'
              << a << b << c << '\n';
    return std::cout ? 0 : 1;
}
