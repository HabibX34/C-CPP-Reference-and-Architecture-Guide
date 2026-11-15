//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.04] std::advance
//! ============================================================================
/// <iterator> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Moves an iterator in place using the operations of its iterator category. A random-access
/// iterator can advance in constant time. Sequential iterators can require one step per element.
//! Parameters and outcome
/// Input. Provide an iterator and displacement that stays within valid positions. Negative movement
/// requires a bidirectional or random-access iterator.
/// Outcome. Returns void and changes the caller's iterator. The classic overload has no bound
/// argument.
/// Language  C++20

//# Standalone source

#include <iterator>
#include <list>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const std::list<int> retries{4, 8, 12};
    auto it = retries.begin();
    //# [1.04.04] std::advance: Moves an iterator in place using the operations of its iterator
    //# category. A random-access iterator can advance in constant time. Sequential iterators can
    //# require one step per element.
    std::advance(it, 2);
    return *it == 12 ? 0 : 1;
}
