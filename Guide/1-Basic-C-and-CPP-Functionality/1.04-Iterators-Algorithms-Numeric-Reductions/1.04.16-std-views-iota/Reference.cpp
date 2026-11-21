//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.16] std::views::iota
//! ============================================================================
/// Index category: Lazy Range Views
/// Header / Library: <ranges> · C++20 standard library

//! Signature / Prototype
/// // Customization point object with unspecified type
/// // Selected call form: std::views::iota(first, bound)

//! Definition and cost
/// Produces an iota_view by incrementing from an initial value toward a bound. The view generates
/// elements on demand. The one-argument form can express an unbounded range.

//! Parameters, return value and failure states
/// Input. Supply a starting value and, for a bounded range, a compatible reachable bound.
/// Outcome. Returns an iota_view. Limit consumption of an unbounded view and keep increments
/// within valid arithmetic.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_16
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.16-std-views-iota/Example.cpp
