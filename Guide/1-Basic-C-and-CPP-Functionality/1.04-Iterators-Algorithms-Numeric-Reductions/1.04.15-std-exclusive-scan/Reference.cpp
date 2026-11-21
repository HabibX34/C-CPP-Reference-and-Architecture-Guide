//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.15] std::exclusive_scan
//! ============================================================================
/// Index category: Numeric Algorithms
/// Header / Library: <numeric> · C++17 standard library. Selected C++20 non-policy overload.

//! Signature / Prototype
/// template<class InputIterator, class OutputIterator, class T>
///   constexpr OutputIterator exclusive_scan(InputIterator first, InputIterator last,
///                                           OutputIterator result, T init);

//! Definition and cost
/// Writes the reduction of the initial value and the input prefix strictly before each position.
/// The first output equals init. The default operation is addition and grouping can differ from a
/// strict left fold.

//! Parameters, return value and failure states
/// Input. Supply a valid input range and destination for the same number of outputs.
/// Outcome. Returns the past-the-end output iterator. Use an arithmetic type that can represent
/// the prefix totals.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_15
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.15-std-exclusive-scan/Example.cpp
