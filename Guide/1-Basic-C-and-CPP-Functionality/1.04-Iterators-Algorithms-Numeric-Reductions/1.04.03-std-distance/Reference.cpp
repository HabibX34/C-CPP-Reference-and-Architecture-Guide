//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.03] std::distance
//! ============================================================================
/// Index category: Iterator Access and Movement
/// Header / Library: <iterator> · C++ standard library

//! Signature / Prototype
/// template<class InputIterator>
///   constexpr typename iterator_traits<InputIterator>::difference_type
///     distance(InputIterator first, InputIterator last);

//! Definition and cost
/// Returns the displacement between iterators. Random-access iterators use subtraction. Other
/// supported iterator categories may traverse the range linearly. Traversal of a single-pass
/// input source can consume it.

//! Parameters, return value and failure states
/// Input. Use iterators in a valid range. For non-random-access traversal, last must be reachable
/// from first.
/// Outcome. Returns the signed difference type. Use an appropriate signed-to-unsigned conversion
/// after validating its range.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_03
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.03-std-distance/Example.cpp
