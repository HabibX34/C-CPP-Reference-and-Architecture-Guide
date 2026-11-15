//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! While do while and explicit termination
//! ============================================================================
/// Adapted from UnSorted/1-BP/3-loop_conditions/4-While_loops.CpP
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// while checks its condition before each iteration. do/while runs the body at least once.
/// A loop needs a condition, cancellation signal or break that makes its exit policy explicit.
/// Check extraction failures when reading within a loop so a failed stream cannot spin.

#include <iostream>
#include <sstream>

int main() {
    //# A bounded while loop
    int number = 0;
    while (number < 4) {
        std::cout << number << '\n';
        ++number;
    }

    //# A do/while with checked input
    std::istringstream input{"0 -3 18"};
    int age{};
    do {
        if (!(input >> age))
            return 1;
    } while (age < 1);

    //# An event-style loop with a deliberate stop condition
    int completed = 0;
    while (true) {
        ++completed;
        if (completed == 3)
            break;
    }
    return number == 4 && age == 18 && completed == 3 ? 0 : 1;
}
