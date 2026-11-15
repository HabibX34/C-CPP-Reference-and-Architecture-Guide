//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Declarations definitions and calls
//! ============================================================================
/// Adapted from UnSorted/1-BP/4-Functions/1-Functions.cpp
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// A declaration states a callable interface. A definition supplies its body.
/// A function returning void performs work without a returned value.
/// A function with a return type produces a value that the caller can use.

#include <iostream>

//# Forward declarations
void greet();
int current_version();

int main() {
    greet();
    std::cout << current_version() << '\n';
    return current_version() == 1 ? 0 : 1;
}

//# Definitions can follow the calling function after declarations
void greet() {
    std::cout << "Hello World\n";
}
int current_version() {
    return 1;
}
