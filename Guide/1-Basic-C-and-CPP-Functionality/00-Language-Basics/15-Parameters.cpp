//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Passing named arguments to a function
//! ============================================================================
/// Adapted from UnSorted/1-BP/4-Functions/4-Functions_Parameters.Cpp
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// A parameter receives the corresponding argument at the call site.
/// The example makes the reference year an argument so the calculation has an explicit baseline.
/// string_view borrows the name only for the duration of the call.

#include <iostream>
#include <string_view>

int age_in_year(int current_age, int reference_year, int target_year) {
    return current_age + (target_year - reference_year);
}

void greet(std::string_view name, int age, int reference_year) {
    std::cout << "Hi " << name << ". Your age in 2050 is " << age_in_year(age, reference_year, 2050)
              << " years.\n";
}

int main() {
    //# Different calls supply different parameter values
    greet("person", 17, 2023);
    greet("someone", 18, 2023);
    return age_in_year(17, 2023, 2050) == 44 ? 0 : 1;
}
