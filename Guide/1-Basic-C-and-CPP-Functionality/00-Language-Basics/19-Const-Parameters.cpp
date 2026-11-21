//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Const value and reference parameters
//! ============================================================================
/// Adapted from UnSorted/1-BP/4-Functions/8-const_parameter.cpp
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// const on a value parameter prevents mutation of the local copy inside the definition.
/// Top-level const on a value parameter does not distinguish an overload.
/// A const reference borrows an object and prevents mutation through that reference.

#include <iostream>
#include <string>

int after_year(int age);
int after_year(const int age) {
    return age + 1;
}

std::size_t name_length(const std::string &name) {
    return name.size();
}

int main() {
    const std::string name = "person";
    std::cout << after_year(18) << ' ' << name_length(name) << '\n';
    return after_year(18) == 19 && name_length(name) == 6 ? 0 : 1;
}
