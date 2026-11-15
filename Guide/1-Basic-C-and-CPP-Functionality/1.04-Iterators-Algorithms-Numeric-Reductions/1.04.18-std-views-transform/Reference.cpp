//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.18] std::views::transform
//! ============================================================================
/// Index category: Lazy Range Views
/// Header / Library: <ranges> · C++20 standard library

//! Signature / Prototype
/// // Range adaptor object with unspecified type
/// // Call forms: std::views::transform(range, f), range | std::views::transform(f)

//! Definition and cost
/// Adapts dereference to apply a callable to each underlying element. Results are evaluated on
/// access and are generally not cached or materialized.

//! Parameters, return value and failure states
/// Input. Provide a compatible callable and a viewable range. Keep borrowed state alive and use a
/// callable satisfying the semantic constraints of the view.
/// Outcome. Returns a transform view. Reference results inherit the lifetime constraints of the
/// callable and source elements.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_18
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.18-std-views-transform/Example.cpp
