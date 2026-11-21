//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.08] std::unordered_set
//! ============================================================================
/// <unordered_set> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Stores unique hash keys with average constant-time membership tests. Adversarial collision
/// patterns can degrade lookup. Bucket reorganization can invalidate iterators.
//! Parameters and outcome
/// Input. Keep key equality and hashing consistent. Use contains when you only need membership.
/// Outcome. contains returns false on absence and can propagate exceptions from supplied hashing or
/// equality.
/// Language  C++20

//# Standalone source

#include <unordered_set>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.08] std::unordered_set: Stores unique hash keys with average constant-time membership
    //# tests. Adversarial collision patterns can degrade lookup. Bucket reorganization can invalidate
    //# iterators.
    const std::unordered_set<int> active{2, 4, 6};
    return active.contains(4) && !active.contains(9) ? 0 : 1;
}
