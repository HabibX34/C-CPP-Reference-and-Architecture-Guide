//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.26] std::chrono::duration
//! ============================================================================
/// <chrono> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Stores a count of ticks. The Period is a compile-time ratio of seconds per tick. Arithmetic and
/// conversions use the representation type and can overflow or truncate.
//! Parameters and outcome
/// Input. Choose units and a representation that can hold the range. Use duration_cast for an
/// explicit conversion with precision loss.
/// Outcome. count returns the raw tick count in this duration's unit. Converting to integer units
/// can discard fractional ticks.
/// Language  C++20

//# Standalone source

#include <chrono>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    using namespace std::chrono;
    constexpr auto budget = seconds{2} + milliseconds{450};
    static_assert(duration_cast<milliseconds>(budget).count() == 2450);
    return duration_cast<seconds>(budget).count() == 2 ? 0 : 1;
}
