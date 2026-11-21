//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.02] std::vector
//! ============================================================================
/// <vector> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A growable contiguous sequence for ordinary element types. vector<bool> is a specialized
/// representation. Reallocation invalidates all iterators, pointers and references into the old
/// storage.
//! Parameters and outcome
/// Input. reserve requests a capacity and leaves size unchanged. Insert constructed elements with
/// push_back or emplace_back.
/// Outcome. A reserve request beyond max_size can throw length_error. Allocation and element
/// operations can throw. Insertion without reallocation still invalidates affected positions,
/// including the old end.
/// Language  C++20

//# Standalone source

#include <vector>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.02] std::vector: A growable contiguous sequence for ordinary element types. vector<bool>
    //# is a specialized representation. Reallocation invalidates all iterators, pointers and
    //# references into the old storage.
    std::vector<int> frames;
    frames.reserve(3);
    for (int i = 0; i < 3; ++i)
        frames.push_back(i);
    return frames.size() == 3 && frames.back() == 2 ? 0 : 1;
}
