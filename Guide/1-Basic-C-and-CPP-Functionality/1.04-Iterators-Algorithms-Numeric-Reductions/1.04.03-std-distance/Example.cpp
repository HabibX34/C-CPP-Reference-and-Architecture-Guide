//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.03] std::distance
//! ============================================================================
/// <iterator> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Returns the displacement between iterators. Random-access iterators use subtraction. Other
/// supported iterator categories may traverse the range linearly. Traversal of a single-pass input
/// source can consume it.
//! Parameters and outcome
/// Input. Use iterators in a valid range. For non-random-access traversal, last must be reachable
/// from first.
/// Outcome. Returns the signed difference type. Use an appropriate signed-to-unsigned conversion
/// after validating its range.
/// Language  C++20

//# Standalone source

#include <iterator>
#include <list>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const std::list<int> ids{1, 5, 9};
    //# [1.04.03] std::distance: Returns the displacement between iterators. Random-access iterators
    //# use subtraction. Other supported iterator categories may traverse the range linearly.
    //# Traversal of a single-pass input source can consume it.
    return std::distance(ids.begin(), ids.end()) == 3 ? 0 : 1;
}
