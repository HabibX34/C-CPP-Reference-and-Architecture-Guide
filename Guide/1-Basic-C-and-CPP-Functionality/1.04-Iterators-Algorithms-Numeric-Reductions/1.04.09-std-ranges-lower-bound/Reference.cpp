//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.09] std::ranges::lower_bound
//! ============================================================================
/// Index category: Sorting Searching and Transforming
/// Header / Library: <algorithm> · C++20 standard library

//! Signature / Prototype
/// // Range overload in namespace std::ranges
/// template<forward_range R, class T, class Proj = identity,
///          indirect_strict_weak_order<const T*, projected<iterator_t<R>, Proj>>
///            Comp = ranges::less>
///   constexpr borrowed_iterator_t<R> lower_bound(R&& r, const T& value,
///                                                 Comp comp = {}, Proj proj = {});

//! Definition and cost
/// Finds the boundary after the elements ordered before the target. It uses logarithmically many
/// comparisons. Forward iterators can still require linearly many increments. The relevant
/// predicate must partition the range.

//! Parameters, return value and failure states
/// Input. Pass a partitioned forward range, target, comparator and optional projection.
/// Outcome. Returns the first qualifying position or end for a safely borrowed range. The
/// position can be an insertion point without being an exact match.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_09
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.09-std-ranges-lower-bound/Example.cpp
