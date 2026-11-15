//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.17] std::views::filter
//! ============================================================================
/// Index category: Lazy Range Views
/// Header / Library: <ranges> · C++20 standard library

//! Signature / Prototype
/// // Range adaptor object with unspecified type
/// // Call forms: std::views::filter(range, pred), range | std::views::filter(pred)

//! Definition and cost
/// Builds a view that walks its underlying range until its predicate accepts an element. A filter
/// over a forward range can cache its initial match. It can rescan later elements as consumers
/// advance.

//! Parameters, return value and failure states
/// Input. Supply a viewable range and a compatible predicate. Respect underlying invalidation and
/// predicate lifetime rules.
/// Outcome. Returns a filter view. Mutating a selected element so it no longer passes the
/// predicate can violate the view contract.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_17
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.17-std-views-filter/Example.cpp
