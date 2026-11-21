//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.19] std::views::take
//! ============================================================================
/// <ranges> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Limits traversal to the first n elements or the source's end, whichever arrives first. The
/// resulting representation can specialize for the input range.
//! Parameters and outcome
/// Input. Provide a viewable range and a nonnegative count representable as its difference type.
/// Outcome. Returns a range adaptor result that is safe to iterate while its underlying sources
/// remain valid.
/// Language  C++20

//# Standalone source

#include <ranges>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    int sum = 0;
    //# [1.04.19] std::views::take: Limits traversal to the first n elements or the source's end,
    //# whichever arrives first. The resulting representation can specialize for the input range.
    for (int n : std::views::iota(10) | std::views::take(3))
        sum += n;
    return sum == 33 ? 0 : 1;
}
