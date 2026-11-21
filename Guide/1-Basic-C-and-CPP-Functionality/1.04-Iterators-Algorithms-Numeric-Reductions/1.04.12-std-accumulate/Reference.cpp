//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.12] std::accumulate
//! ============================================================================
/// Index category: Numeric Algorithms
/// Header / Library: <numeric> · C++ standard library. constexpr in C++20.

//! Signature / Prototype
/// template<class InputIterator, class T>
///   constexpr T accumulate(InputIterator first, InputIterator last, T init);
/// template<class InputIterator, class T, class BinaryOperation>
///   constexpr T accumulate(InputIterator first, InputIterator last, T init,
///                          BinaryOperation binary_op);

//! Definition and cost
/// Performs a left fold in input order. Since C++20, each step moves the accumulator into the
/// binary operation or plus expression. The initial value establishes the accumulator and result
/// type.

//! Parameters, return value and failure states
/// Input. Pass a valid range, intentional initial type and optional operation.
/// Outcome. Returns the final T. Use a wide enough type and an operation whose arithmetic can
/// handle the entire range.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_12
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.12-std-accumulate/Example.cpp
