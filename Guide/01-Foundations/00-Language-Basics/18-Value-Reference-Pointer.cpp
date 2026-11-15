//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Value reference and pointer parameters
//! ============================================================================
/// Adapted from UnSorted/1-BP/4-Functions/7-passing.cpp
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// A value parameter is a separate object. Mutating it does not mutate the caller's int.
/// A reference aliases the referred object. A pointer parameter contains an address value.
/// Use & in a reference parameter declaration and * in a pointer parameter declaration.
/// The pointer interface explicitly accepts null in this example.

#include <iostream>

int squared_value(int number) {
    return number * number;
}
void square_reference(int &number) {
    number *= number;
}
bool square_pointer(int *number) {
    if (!number)
        return false;
    *number *= *number;
    return true;
}

int main() {
    //# Start each demonstration from the same bounded input
    int by_value = 8;
    const int result = squared_value(by_value);
    int by_reference = 8;
    square_reference(by_reference);
    int by_pointer = 8;
    if (!square_pointer(&by_pointer) || square_pointer(nullptr))
        return 1;
    std::cout << by_value << ' ' << result << ' ' << by_reference << ' ' << by_pointer << '\n';
    return by_value == 8 && result == 64 && by_reference == 64 && by_pointer == 64 ? 0 : 1;
}
