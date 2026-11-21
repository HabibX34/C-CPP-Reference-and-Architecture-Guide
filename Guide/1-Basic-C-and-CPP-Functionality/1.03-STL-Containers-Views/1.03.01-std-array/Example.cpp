//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.01] std::array
//! ============================================================================
/// <array> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// An aggregate with a compile-time extent and contiguous element storage. Elements belong directly
/// to the object. Copy and assignment work element by element.
//! Parameters and outcome
/// Input. Supply element type T and extent N. Use value initialization when elements must start
/// initialized.
/// Outcome. size returns N. at checks bounds and can throw out_of_range. Indexing, front and back
/// require a valid element.
/// Language  C++20

//# Standalone source

#include <array>
#include <numeric>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.01] std::array: An aggregate with a compile-time extent and contiguous element storage.
    //# Elements belong directly to the object. Copy and assignment work element by element.
    constexpr std::array<int, 3> channels{10, 20, 30};
    static_assert(channels.size() == 3);
    return std::accumulate(channels.begin(), channels.end(), 0) == 60 ? 0 : 1;
}
