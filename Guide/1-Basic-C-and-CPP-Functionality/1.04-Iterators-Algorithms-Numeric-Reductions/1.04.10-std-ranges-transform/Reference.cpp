//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.10] std::ranges::transform
//! ============================================================================
/// Index category: Sorting Searching and Transforming
/// Header / Library: <algorithm> · C++20 standard library

//! Signature / Prototype
/// // Unary range overload in namespace std::ranges
/// template<input_range R, weakly_incrementable O, copy_constructible F,
///          class Proj = identity>
///   requires indirectly_writable<O, indirect_result_t<F&, projected<iterator_t<R>, Proj>>>
///   constexpr unary_transform_result<borrowed_iterator_t<R>, O>
///     transform(R&& r, O result, F op, Proj proj = {});

//! Definition and cost
/// Applies a unary operation to each projected element and writes one result per input element.
/// It accepts a writable output iterator and does not grow raw buffers by itself.

//! Parameters, return value and failure states
/// Input. Supply sufficient destination space or an appending iterator, plus a compatible
/// operation and optional projection.
/// Outcome. Returns input and output positions after the transformed range. A non-borrowed input
/// range yields a dangling marker for the input position.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_10
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.10-std-ranges-transform/Example.cpp
