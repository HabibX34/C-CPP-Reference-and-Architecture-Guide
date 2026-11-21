//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.19] std::views::take
//! ============================================================================
/// Index category: Lazy Range Views
/// Header / Library: <ranges> · C++20 standard library

//! Signature / Prototype
/// // Range adaptor object with unspecified type
/// // Call forms: std::views::take(range, n), range | std::views::take(n)

//! Definition and cost
/// Limits traversal to the first n elements or the source's end, whichever arrives first. The
/// resulting representation can specialize for the input range.

//! Parameters, return value and failure states
/// Input. Provide a viewable range and a nonnegative count representable as its difference type.
/// Outcome. Returns a range adaptor result that is safe to iterate while its underlying sources
/// remain valid.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_19
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.19-std-views-take/Example.cpp
