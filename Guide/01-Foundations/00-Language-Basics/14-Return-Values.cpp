//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Returning values
//! ============================================================================
/// Adapted from UnSorted/1-BP/4-Functions/3-Functions_retrun.CpP
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// The return expression supplies a result compatible with the declared return type.
/// Calling a function and ignoring its result does not print the result.
/// Returning an owning string by value gives the caller its own lifetime.

#include <iostream>
#include <string>

int number() {
    return 1092;
}
std::string person_name() {
    return "person";
}

int main() {
    //# The caller chooses how to use each result
    const int saved = number();
    const auto name = person_name();
    std::cout << saved << '\n' << name << '\n';
    return saved == 1092 && name == "person" ? 0 : 1;
}
