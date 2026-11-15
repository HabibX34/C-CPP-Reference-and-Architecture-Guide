//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.04] std::advance
//! ============================================================================
/// Index category: Iterator Access and Movement
/// Header / Library: <iterator> · C++ standard library

//! Signature / Prototype
/// template<class InputIterator, class Distance>
///   constexpr void advance(InputIterator& i, Distance n);

//! Definition and cost
/// Moves an iterator in place using the operations of its iterator category. A random-access
/// iterator can advance in constant time. Sequential iterators can require one step per element.

//! Parameters, return value and failure states
/// Input. Provide an iterator and displacement that stays within valid positions. Negative
/// movement requires a bidirectional or random-access iterator.
/// Outcome. Returns void and changes the caller's iterator. The classic overload has no bound
/// argument.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_04
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.04-std-advance/Example.cpp
