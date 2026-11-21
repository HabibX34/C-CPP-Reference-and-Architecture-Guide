//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! If else switch and the conditional operator
//! ============================================================================
/// Adapted from UnSorted/1-BP/3-loop_conditions/2-if_Conditional.CpP
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// An if/else-if chain selects the first true branch. Put specific conditions before broader ones.
/// The conditional operator selects one expression. It is useful for a short value choice.
/// switch accepts integral or enumeration conditions. case labels are constant expressions.
/// break leaves the switch. Fallthrough is deliberate when an earlier case does not break.

#include <iostream>
#include <string_view>

constexpr std::string_view admission(int age) {
    if (age > 60)
        return "senior";
    if (age >= 18)
        return "adult";
    return "minor";
}

int main() {
    //# Age 66 reaches the specific branch before the adult branch
    constexpr int age = 66;
    static_assert(admission(age) == "senior");
    std::cout << admission(age) << '\n';
    const int number = 10;
    std::cout << (number % 2 == 0 ? "EVEN" : "ODD") << '\n';

    enum class Command { run, pause, stop };
    constexpr Command command = Command::pause;
    switch (command) {
    case Command::run:
        std::cout << "running\n";
        break;
    case Command::pause:
        std::cout << "paused\n";
        break;
    case Command::stop:
        std::cout << "stopped\n";
        break;
    }
    return std::cout ? 0 : 1;
}
