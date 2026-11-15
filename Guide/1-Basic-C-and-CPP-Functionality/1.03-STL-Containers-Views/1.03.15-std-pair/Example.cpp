//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.15] std::pair
//! ============================================================================
/// <utility> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Holds two values with independent types. Copy, move and comparison depend on the element types
/// and selected operations. A pair supports structured binding.
//! Parameters and outcome
/// Input. Provide compatible element values. Name a domain struct when a positional pair obscures
/// meaning.
/// Outcome. Access through first and second or bind the elements. Reference element types retain
/// their referent lifetime requirements.
/// Language  C++20

//# Standalone source

#include <utility>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.15] std::pair: Holds two values with independent types. Copy, move and comparison depend
    //# on the element types and selected operations. A pair supports structured binding.
    const auto bounds = std::pair{10, 20};
    const auto [min, max] = bounds;
    return min <= 15 && 15 <= max ? 0 : 1;
}
