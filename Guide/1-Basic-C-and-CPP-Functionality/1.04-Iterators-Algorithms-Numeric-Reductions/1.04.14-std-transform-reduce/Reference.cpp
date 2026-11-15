//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.14] std::transform_reduce
//! ============================================================================
/// Index category: Numeric Algorithms
/// Header / Library: <numeric> · C++17 standard library. Selected C++20 non-policy overload.

//! Signature / Prototype
/// template<class InputIterator, class T, class BinaryOperation, class UnaryOperation>
///   constexpr T transform_reduce(InputIterator first, InputIterator last, T init,
///                                BinaryOperation binary_op, UnaryOperation unary_op);

//! Definition and cost
/// Applies a unary transformation and reduces its outputs without requiring a caller-side
/// intermediate array. Reduction allows unspecified grouping and ordering.

//! Parameters, return value and failure states
/// Input. Supply the valid range, identity or initial value and compatible operations. Keep
/// callbacks free of sequencing dependencies.
/// Outcome. Returns T. Handle overflow and floating-point reproducibility separately from
/// algorithm choice.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_14
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.14-std-transform-reduce/Example.cpp
