//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Boolean logic and short circuiting
//! ============================================================================
/// Adapted from UnSorted/1-BP/3-loop_conditions/3-Logical_operators.cPp
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// Built-in && and || evaluate the left operand first and can skip the right operand.
/// ! negates a Boolean condition. Bitwise & and | have different semantics.

#include <iostream>

int main() {
    const bool first = true;
    const bool last = false;
    //# Truth values
    std::cout << std::boolalpha << (first && last) << ' ' << (first || last) << ' ' << !first
              << '\n';

    //# Check a pointer before evaluating the dereference
    const int *optional = nullptr;
    const bool positive = optional != nullptr && *optional > 0;
    int evaluations = 0;
    const bool skipped = first || (++evaluations > 0);
    return !positive && skipped && evaluations == 0 ? 0 : 1;
}
