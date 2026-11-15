//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.04] std::list
//! ============================================================================
/// <list> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A linked sequence with bidirectional traversal and stable iterators to elements that remain
/// present. Insertion and erasure at a known position avoid relocating other elements. Node
/// allocation and pointer traversal affect locality.
//! Parameters and outcome
/// Input. Pass a dereferenceable iterator from the correct list to erase. Splicing between lists
/// requires compatible allocators.
/// Outcome. erase returns an iterator to the following element or end. Iterators to the erased
/// element are invalid.
/// Language  C++20

//# Standalone source

#include <iterator>
#include <list>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.04] std::list: A linked sequence with bidirectional traversal and stable iterators to
    //# elements that remain present. Insertion and erasure at a known position avoid relocating other
    //# elements. Node allocation and pointer traversal affect locality.
    std::list<int> jobs{100, 200, 300};
    const auto keep = std::prev(jobs.end());
    const auto next = jobs.erase(std::next(jobs.begin()));
    return keep == next && *keep == 300 ? 0 : 1;
}
