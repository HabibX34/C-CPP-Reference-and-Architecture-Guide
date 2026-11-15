//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Formatted input and line input
//! ============================================================================
/// Adapted from UnSorted/1-BP/3-loop_conditions/1-Simple_IO.cc
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// operator>> extracts one formatted field. getline reads a whole logical line.
/// A formatted extraction leaves its delimiter in the stream. Consume the remaining line deliberately.
/// setprecision controls significant digits by default and decimal places with fixed.
/// The fixture below uses an istringstream so the lesson runs without waiting for a terminal.

#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

int main() {
    std::istringstream input{"Habib\nHabib H\n"};
    std::string first_name;
    std::string full_name;

    //# Read one field and then the next line
    if (!(input >> first_name))
        return 1;
    input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (!std::getline(input, full_name))
        return 1;
    std::cout << first_name << '\n' << full_name << '\n';

    //# write uses a byte count. Precision affects numeric formatting.
    std::cout.write("Hello World", 5);
    std::cout << '\n'
              << std::setprecision(5) << 3.14524352 << '\n'
              << std::fixed << std::setprecision(3) << 3.14524352 << '\n';
    return first_name == "Habib" && full_name == "Habib H" && std::cout ? 0 : 1;
}
