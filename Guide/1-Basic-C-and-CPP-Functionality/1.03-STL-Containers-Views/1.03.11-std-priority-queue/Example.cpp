//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.11] std::priority_queue
//! ============================================================================
/// <queue> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A heap adaptor exposing the element with highest priority under its comparator. The default
/// comparator makes the largest value appear first. Top access is constant time and ordinary
/// insertion and removal use logarithmic heap operations.
//! Parameters and outcome
/// Input. Supply a strict weak ordering and require a nonempty queue before top or pop.
/// Outcome. top returns a const reference. Equal priority does not guarantee FIFO order. Add a
/// sequence number to the comparison if that order matters.
/// Language  C++20

//# Standalone source

#include <functional>
#include <queue>
#include <vector>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.11] std::priority_queue: A heap adaptor exposing the element with highest priority under
    //# its comparator. The default comparator makes the largest value appear first. Top access is
    //# constant time and ordinary insertion and removal use logarithmic heap operations.
    std::priority_queue<int, std::vector<int>, std::greater<int>> deadlines;
    deadlines.push(200);
    deadlines.push(100);
    return deadlines.top() == 100 ? 0 : 1;
}
