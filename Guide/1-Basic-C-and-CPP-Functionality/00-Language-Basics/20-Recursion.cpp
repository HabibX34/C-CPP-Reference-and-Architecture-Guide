//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Recursive calls and base cases
//! ============================================================================
/// Adapted from UnSorted/1-BP/4-Functions/9-recursion.cpp
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// A recursive call solves a smaller subproblem until a base case returns.
/// Depth consumes resources. A bounded input prevents uncontrolled recursion in this fixture.
/// The factorial wrapper limits input to the range whose result fits in uint64_t.

#include <cstdint>
#include <iostream>
#include <stdexcept>

void hello_world(unsigned remaining) {
    if (remaining == 0)
        return;
    std::cout << "Hello World\n";
    hello_world(remaining - 1);
}

std::uint64_t factorial_step(unsigned n) {
    return n < 2 ? 1 : n * factorial_step(n - 1);
}

std::uint64_t factorial(unsigned n) {
    if (n > 20)
        throw std::out_of_range("factorial supports n <= 20");
    return factorial_step(n);
}

int main() {
    //# This call depth is fixed and small
    hello_world(3);
    std::cout << factorial(10) << '\n';
    return factorial(0) == 1 && factorial(10) == 3628800 ? 0 : 1;
}
