//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Global local and nested scope
//! ============================================================================
/// Adapted from UnSorted/1-BP/4-Functions/6-Scope.CpP
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// A name is visible within its scope subject to declaration and lookup rules.
/// An inner declaration can hide a same-named outer declaration.
/// The global scope qualifier can select a hidden global name.

#include <iostream>
#include <string>

const int age = 19;
const std::string name = "person";

int main() {
    //# Local variables are separate objects
    const int age = 15;
    const std::string local_name = "someone";
    std::cout << age << ' ' << ::age << '\n' << local_name << ' ' << ::name << '\n';
    {
        const int inner_age = 12;
        std::cout << inner_age << '\n';
    }
    return age == 15 && ::age == 19 ? 0 : 1;
}
