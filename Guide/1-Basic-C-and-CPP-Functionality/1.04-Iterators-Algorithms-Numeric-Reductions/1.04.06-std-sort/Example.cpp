//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.06] std::sort
//! ============================================================================
/// <algorithm> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Reorders a mutable random-access range in place using O(N log N) comparisons. The algorithm does
/// not preserve equivalent-element order. Implementations may use different sorting techniques.
//! Parameters and outcome
/// Input. Provide a valid half-open range and a strict weak ordering. The comparison cannot change
/// compared values.
/// Outcome. Returns void. With the shown non-policy overload, exceptions from comparison or
/// movement can propagate after partial reordering.
/// Language  C++20

//# Standalone source

#include <algorithm>
#include <array>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::array<int, 4> sizes{8, 2, 5, 3};
    //# [1.04.06] std::sort: Reorders a mutable random-access range in place using O(N log N)
    //# comparisons. The algorithm does not preserve equivalent-element order. Implementations may use
    //# different sorting techniques.
    std::sort(sizes.begin(), sizes.end(), [](int a, int b) { return a < b; });
    return sizes == std::array{2, 3, 5, 8} ? 0 : 1;
}
