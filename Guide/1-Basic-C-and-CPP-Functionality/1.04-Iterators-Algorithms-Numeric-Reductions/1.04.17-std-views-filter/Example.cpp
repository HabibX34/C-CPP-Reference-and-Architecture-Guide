//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.17] std::views::filter
//! ============================================================================
/// <ranges> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Builds a view that walks its underlying range until its predicate accepts an element. A filter
/// over a forward range can cache its initial match. It can rescan later elements as consumers
/// advance.
//! Parameters and outcome
/// Input. Supply a viewable range and a compatible predicate. Respect underlying invalidation and
/// predicate lifetime rules.
/// Outcome. Returns a filter view. Mutating a selected element so it no longer passes the predicate
/// can violate the view contract.
/// Language  C++20

//# Standalone source

#include <array>
#include <ranges>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::array values{1, 2, 3, 4, 5};
    //# [1.04.17] std::views::filter: Builds a view that walks its underlying range until its
    //# predicate accepts an element. A filter over a forward range can cache its initial match. It
    //# can rescan later elements as consumers advance.
    auto even = values | std::views::filter([](int n) { return n % 2 == 0; });
    int sum = 0;
    for (const int n : even)
        sum += n;
    return sum == 6 ? 0 : 1;
}
