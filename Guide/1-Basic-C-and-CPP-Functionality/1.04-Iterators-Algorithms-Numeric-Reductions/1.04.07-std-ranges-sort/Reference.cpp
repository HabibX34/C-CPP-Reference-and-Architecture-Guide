//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.07] std::ranges::sort
//! ============================================================================
/// Index category: Sorting Searching and Transforming
/// Header / Library: <algorithm> · C++20 standard library

//! Signature / Prototype
/// // Range overload in namespace std::ranges
/// template<random_access_range R, class Comp = ranges::less, class Proj = identity>
///   requires sortable<iterator_t<R>, Comp, Proj>
///   constexpr borrowed_iterator_t<R> sort(R&& r, Comp comp = {}, Proj proj = {});

//! Definition and cost
/// Sorts a range in place using a comparator and optional projection. The standard specifies the
/// call through an algorithm function object. A pointer-to-member projection can choose a field
/// without a handwritten comparator.

//! Parameters, return value and failure states
/// Input. Pass a sortable random-access range. The projected comparison must satisfy strict weak
/// ordering.
/// Outcome. Returns the end iterator when the result can safely borrow from the range, otherwise
/// ranges::dangling.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_07
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.07-std-ranges-sort/Example.cpp
