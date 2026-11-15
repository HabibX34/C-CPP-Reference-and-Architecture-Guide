//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! For loops break and continue
//! ============================================================================
/// Adapted from UnSorted/1-BP/3-loop_conditions/5-For_loops.CPp
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// A for statement separates initialization, condition and iteration expression.
/// continue skips the rest of the current body and still reaches the for iteration expression.
/// break exits the innermost loop or switch.

#include <array>
#include <iostream>

int main() {
    //# Counted iteration
    for (int index = 0; index < 4; ++index)
        std::cout << index << ' ';
    std::cout << '\n';

    //# Stop at a boundary
    int before_stop = 0;
    for (int value = 0; value <= 20; ++value) {
        if (value == 8)
            break;
        ++before_stop;
    }

    //# Skip one value
    int kept = 0;
    for (int value = 0; value <= 20; ++value) {
        if (value == 8)
            continue;
        ++kept;
    }

    //! Range iteration can borrow each element
    std::array values{1, 2, 3};
    for (int &value : values)
        value *= 2;
    return before_stop == 8 && kept == 20 && values == std::array{2, 4, 6} ? 0 : 1;
}
