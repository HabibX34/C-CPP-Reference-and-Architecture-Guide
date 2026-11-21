//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.16] std::views::iota
//! ============================================================================
/// <ranges> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Produces an iota_view by incrementing from an initial value toward a bound. The view generates
/// elements on demand. The one-argument form can express an unbounded range.
//! Parameters and outcome
/// Input. Supply a starting value and, for a bounded range, a compatible reachable bound.
/// Outcome. Returns an iota_view. Limit consumption of an unbounded view and keep increments within
/// valid arithmetic.
/// Language  C++20

//# Standalone source

#include <ranges>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    int sum = 0;
    //# [1.04.16] std::views::iota: Produces an iota_view by incrementing from an initial value toward
    //# a bound. The view generates elements on demand. The one-argument form can express an unbounded
    //# range.
    for (int id : std::views::iota(1, 5))
        sum += id;
    return sum == 10 ? 0 : 1;
}
