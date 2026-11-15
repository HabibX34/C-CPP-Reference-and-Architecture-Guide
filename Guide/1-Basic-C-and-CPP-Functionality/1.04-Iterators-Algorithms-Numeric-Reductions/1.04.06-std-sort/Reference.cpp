//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.06] std::sort
//! ============================================================================
/// Index category: Sorting Searching and Transforming
/// Header / Library: <algorithm> · C++ standard library

//! Signature / Prototype
/// template<class RandomAccessIterator, class Compare>
///   constexpr void sort(RandomAccessIterator first, RandomAccessIterator last,
///                       Compare comp);

//! Definition and cost
/// Reorders a mutable random-access range in place using O(N log N) comparisons. The algorithm
/// does not preserve equivalent-element order. Implementations may use different sorting
/// techniques.

//! Parameters, return value and failure states
/// Input. Provide a valid half-open range and a strict weak ordering. The comparison cannot
/// change compared values.
/// Outcome. Returns void. With the shown non-policy overload, exceptions from comparison or
/// movement can propagate after partial reordering.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_06
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.06-std-sort/Example.cpp
