//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.13] std::reduce
//! ============================================================================
/// Index category: Numeric Algorithms
/// Header / Library: <numeric> · C++17 standard library. Selected C++20 non-policy overload.

//! Signature / Prototype
/// template<class InputIterator, class T>
///   constexpr T reduce(InputIterator first, InputIterator last, T init);

//! Definition and cost
/// Combines input elements and the initial value with generalized summation. The grouping and
/// operand order can differ from input order. The shown overload uses addition.

//! Parameters, return value and failure states
/// Input. Supply a range and initial value. Use operations and value ranges for which allowed
/// reassociations preserve the required result.
/// Outcome. Returns a T. Floating-point rounding can vary with grouping. The shown overload has
/// no execution-policy argument.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_13
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.13-std-reduce/Example.cpp
