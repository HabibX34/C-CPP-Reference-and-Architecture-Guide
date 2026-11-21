//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.18] std::views::transform
//! ============================================================================
/// <ranges> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Adapts dereference to apply a callable to each underlying element. Results are evaluated on
/// access and are generally not cached or materialized.
//! Parameters and outcome
/// Input. Provide a compatible callable and a viewable range. Keep borrowed state alive and use a
/// callable satisfying the semantic constraints of the view.
/// Outcome. Returns a transform view. Reference results inherit the lifetime constraints of the
/// callable and source elements.
/// Language  C++20

//# Standalone source

#include <array>
#include <ranges>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::array seconds{1, 2, 3};
    //# [1.04.18] std::views::transform: Adapts dereference to apply a callable to each underlying
    //# element. Results are evaluated on access and are generally not cached or materialized.
    auto milliseconds = seconds | std::views::transform([](int s) { return s * 1000; });
    return *milliseconds.begin() == 1000 ? 0 : 1;
}
