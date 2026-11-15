//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.08] std::ranges::find_if
//! ============================================================================
/// Index category: Sorting Searching and Transforming
/// Header / Library: <algorithm> · C++20 standard library

//! Signature / Prototype
/// // Range overload in namespace std::ranges
/// template<input_range R, class Proj = identity,
///          indirect_unary_predicate<projected<iterator_t<R>, Proj>> Pred>
///   constexpr borrowed_iterator_t<R> find_if(R&& r, Pred pred, Proj proj = {});

//! Definition and cost
/// Scans an input range until the predicate accepts a projected element. The scan performs at
/// most one predicate application per position.

//! Parameters, return value and failure states
/// Input. Pass a compatible predicate and optional projection. Keep an owning range alive to use
/// its returned iterator.
/// Outcome. Returns the first match or the end iterator when borrowing is possible, otherwise
/// ranges::dangling.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_08
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.08-std-ranges-find-if/Example.cpp
