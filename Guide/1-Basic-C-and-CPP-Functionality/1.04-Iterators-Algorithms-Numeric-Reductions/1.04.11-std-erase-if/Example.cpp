//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.11] std::erase_if
//! ============================================================================
/// <vector> · C++20 standard library. Other containers declare their own overloads.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Removes the vector elements for which the predicate is true, compacts survivors and shrinks the
/// size. The vector overload has linear complexity and preserves the order of surviving elements.
//! Parameters and outcome
/// Input. Pass a mutable vector and a predicate valid for its elements. The predicate must not
/// mutate the examined element.
/// Outcome. Returns the number erased. Do not retain affected iterators or assume a
/// still-addressable position represents the same logical element.
/// Language  C++20

//# Standalone source

#include <vector>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::vector<int> scores{12, -1, 9, -1};
    //# [1.04.11] std::erase_if: Removes the vector elements for which the predicate is true, compacts
    //# survivors and shrinks the size. The vector overload has linear complexity and preserves the
    //# order of surviving elements.
    const auto removed = std::erase_if(scores, [](int n) { return n < 0; });
    return removed == 2 && scores == std::vector<int>{12, 9} ? 0 : 1;
}
