//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Functions returning void
//! ============================================================================
/// Adapted from UnSorted/1-BP/4-Functions/2-Functions_void.cpp
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// void describes the absence of a returned value. It does not prevent output or other effects.
/// A declaration and a later definition must agree on the callable signature.

#include <iostream>

void hello_world();

void greet_friend() {
    //# A definition is also a declaration
    std::cout << "Hello friend\n";
}

void hello_world() {
    std::cout << "Hello World\n";
}

int main() {
    hello_world();
    greet_friend();
    return std::cout ? 0 : 1;
}
