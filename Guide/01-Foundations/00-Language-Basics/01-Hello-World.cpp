//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Program structure and console output
//! ============================================================================
/// Adapted from UnSorted/1-BP/1-Basic/basic.cPP
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// main is the program entry point. Returning zero reports successful completion.
/// Most simple statements end with a semicolon. A block uses matching braces.
/// The newline character moves output to a new line without requesting a flush.

#include <iostream>

//# A complete first program
int main() {
    std::cout << "Hello World\n";
    std::cout << 1224 << '\n';
    return std::cout ? 0 : 1;
}
