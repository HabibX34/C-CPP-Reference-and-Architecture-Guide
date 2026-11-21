//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.09] std::ranges::lower_bound
//! ============================================================================
/// <algorithm> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Finds the boundary after the elements ordered before the target. It uses logarithmically many
/// comparisons. Forward iterators can still require linearly many increments. The relevant
/// predicate must partition the range.
//! Parameters and outcome
/// Input. Pass a partitioned forward range, target, comparator and optional projection.
/// Outcome. Returns the first qualifying position or end for a safely borrowed range. The position
/// can be an insertion point without being an exact match.
/// Language  C++20

//# Standalone source

#include <algorithm>
#include <array>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::array queue{4, 8, 8, 12};
    //# [1.04.09] std::ranges::lower_bound: Finds the boundary after the elements ordered before the
    //# target. It uses logarithmically many comparisons. Forward iterators can still require linearly
    //# many increments. The relevant predicate must partition the range.
    const auto it = std::ranges::lower_bound(queue, 8);
    return it == queue.begin() + 1 ? 0 : 1;
}
