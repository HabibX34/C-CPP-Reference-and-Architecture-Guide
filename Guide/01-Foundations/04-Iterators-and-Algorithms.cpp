//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04] Iterators Algorithms & Numeric Reductions
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

/// Half-open ranges let an empty sequence use equal endpoints. Algorithms require valid endpoints
/// from the same sequence unless their signature specifies a different contract. Separate algorithm
/// cost from iterator traversal, allocation and the cost of a callback.

//! Iterator Access and Movement

//! ================================================================
//! [1.04.01] std::begin
/// Header / Library  <iterator> · C++ standard library
///
//! Signature / Prototype
/// template<class C> constexpr auto begin(C& c) -> decltype(c.begin());
/// template<class C> constexpr auto begin(const C& c) -> decltype(c.begin());
/// template<class T, size_t N> constexpr T* begin(T (&array)[N]) noexcept;
///
//! Core Definition
/// Obtains the first iterator or array pointer. The shown container overloads delegate to the
/// matching begin member and preserve constness.
//! Parameters and Return Value
/// Input. Provide a compatible container or a bounded built-in array.
/// Outcome. The result equals end for an empty container. Dereference only when the range contains
/// an element.
//# Complete example  Guide/01-Foundations/Examples/1_04_01-std-begin.cpp

//! ================================================================
//! [1.04.02] std::end
/// Header / Library  <iterator> · C++ standard library
///
//! Signature / Prototype
/// template<class C> constexpr auto end(C& c) -> decltype(c.end());
/// template<class C> constexpr auto end(const C& c) -> decltype(c.end());
/// template<class T, size_t N> constexpr T* end(T (&array)[N]) noexcept;
///
//! Core Definition
/// Obtains the past-the-end iterator or pointer. The sentinel is useful for stopping and for valid
/// subtraction on supported iterator categories.
//! Parameters and Return Value
/// Input. Provide a compatible container or a bounded built-in array.
/// Outcome. The result denotes the range boundary. Dereferencing it is invalid.
//# Complete example  Guide/01-Foundations/Examples/1_04_02-std-end.cpp

//! ================================================================
//! [1.04.03] std::distance
/// Header / Library  <iterator> · C++ standard library
///
//! Signature / Prototype
/// template<class InputIterator>
///   constexpr typename iterator_traits<InputIterator>::difference_type
///     distance(InputIterator first, InputIterator last);
///
//! Core Definition
/// Returns the displacement between iterators. Random-access iterators use subtraction. Other
/// supported iterator categories may traverse the range linearly. Traversal of a single-pass input
/// source can consume it.
//! Parameters and Return Value
/// Input. Use iterators in a valid range. For non-random-access traversal, last must be reachable
/// from first.
/// Outcome. Returns the signed difference type. Use an appropriate signed-to-unsigned conversion
/// after validating its range.
//# Complete example  Guide/01-Foundations/Examples/1_04_03-std-distance.cpp

//! ================================================================
//! [1.04.04] std::advance
/// Header / Library  <iterator> · C++ standard library
///
//! Signature / Prototype
/// template<class InputIterator, class Distance>
///   constexpr void advance(InputIterator& i, Distance n);
///
//! Core Definition
/// Moves an iterator in place using the operations of its iterator category. A random-access
/// iterator can advance in constant time. Sequential iterators can require one step per element.
//! Parameters and Return Value
/// Input. Provide an iterator and displacement that stays within valid positions. Negative movement
/// requires a bidirectional or random-access iterator.
/// Outcome. Returns void and changes the caller's iterator. The classic overload has no bound
/// argument.
//# Complete example  Guide/01-Foundations/Examples/1_04_04-std-advance.cpp

//! ================================================================
//! [1.04.05] std::back_inserter
/// Header / Library  <iterator> · C++ standard library
///
//! Signature / Prototype
/// template<class Container>
///   constexpr back_insert_iterator<Container> back_inserter(Container& x);
///
//! Core Definition
/// Creates an output iterator whose assignments append through push_back. It retains access to the
/// destination container and grows the container as assignments arrive.
//! Parameters and Return Value
/// Input. Pass a live container supporting push_back. Pre-reserve capacity when useful. Avoid
/// reading from a source range invalidated by the appends.
/// Outcome. Returns the adaptor. Its later assignments can throw if append allocates or constructs
/// an element unsuccessfully.
//# Complete example  Guide/01-Foundations/Examples/1_04_05-std-back-inserter.cpp

//! Sorting Searching and Transforming

//! ================================================================
//! [1.04.06] std::sort
/// Header / Library  <algorithm> · C++ standard library
///
//! Signature / Prototype
/// template<class RandomAccessIterator, class Compare>
///   constexpr void sort(RandomAccessIterator first, RandomAccessIterator last,
///                       Compare comp);
///
//! Core Definition
/// Reorders a mutable random-access range in place using O(N log N) comparisons. The algorithm does
/// not preserve equivalent-element order. Implementations may use different sorting techniques.
//! Parameters and Return Value
/// Input. Provide a valid half-open range and a strict weak ordering. The comparison cannot change
/// compared values.
/// Outcome. Returns void. With the shown non-policy overload, exceptions from comparison or
/// movement can propagate after partial reordering.
//# Complete example  Guide/01-Foundations/Examples/1_04_06-std-sort.cpp

//! ================================================================
//! [1.04.07] std::ranges::sort
/// Header / Library  <algorithm> · C++20 standard library
///
//! Signature / Prototype
/// // Range overload in namespace std::ranges
/// template<random_access_range R, class Comp = ranges::less, class Proj = identity>
///   requires sortable<iterator_t<R>, Comp, Proj>
///   constexpr borrowed_iterator_t<R> sort(R&& r, Comp comp = {}, Proj proj = {});
///
//! Core Definition
/// Sorts a range in place using a comparator and optional projection. The standard specifies the
/// call through an algorithm function object. A pointer-to-member projection can choose a field
/// without a handwritten comparator.
//! Parameters and Return Value
/// Input. Pass a sortable random-access range. The projected comparison must satisfy strict weak
/// ordering.
/// Outcome. Returns the end iterator when the result can safely borrow from the range, otherwise
/// ranges::dangling.
//# Complete example  Guide/01-Foundations/Examples/1_04_07-std-ranges-sort.cpp

//! ================================================================
//! [1.04.08] std::ranges::find_if
/// Header / Library  <algorithm> · C++20 standard library
///
//! Signature / Prototype
/// // Range overload in namespace std::ranges
/// template<input_range R, class Proj = identity,
///          indirect_unary_predicate<projected<iterator_t<R>, Proj>> Pred>
///   constexpr borrowed_iterator_t<R> find_if(R&& r, Pred pred, Proj proj = {});
///
//! Core Definition
/// Scans an input range until the predicate accepts a projected element. The scan performs at most
/// one predicate application per position.
//! Parameters and Return Value
/// Input. Pass a compatible predicate and optional projection. Keep an owning range alive to use
/// its returned iterator.
/// Outcome. Returns the first match or the end iterator when borrowing is possible, otherwise
/// ranges::dangling.
//# Complete example  Guide/01-Foundations/Examples/1_04_08-std-ranges-find-if.cpp

//! ================================================================
//! [1.04.09] std::ranges::lower_bound
/// Header / Library  <algorithm> · C++20 standard library
///
//! Signature / Prototype
/// // Range overload in namespace std::ranges
/// template<forward_range R, class T, class Proj = identity,
///          indirect_strict_weak_order<const T*, projected<iterator_t<R>, Proj>>
///            Comp = ranges::less>
///   constexpr borrowed_iterator_t<R> lower_bound(R&& r, const T& value,
///                                                 Comp comp = {}, Proj proj = {});
///
//! Core Definition
/// Finds the boundary after the elements ordered before the target. It uses logarithmically many
/// comparisons. Forward iterators can still require linearly many increments. The relevant
/// predicate must partition the range.
//! Parameters and Return Value
/// Input. Pass a partitioned forward range, target, comparator and optional projection.
/// Outcome. Returns the first qualifying position or end for a safely borrowed range. The position
/// can be an insertion point without being an exact match.
//# Complete example  Guide/01-Foundations/Examples/1_04_09-std-ranges-lower-bound.cpp

//! ================================================================
//! [1.04.10] std::ranges::transform
/// Header / Library  <algorithm> · C++20 standard library
///
//! Signature / Prototype
/// // Unary range overload in namespace std::ranges
/// template<input_range R, weakly_incrementable O, copy_constructible F,
///          class Proj = identity>
///   requires indirectly_writable<O, indirect_result_t<F&, projected<iterator_t<R>, Proj>>>
///   constexpr unary_transform_result<borrowed_iterator_t<R>, O>
///     transform(R&& r, O result, F op, Proj proj = {});
///
//! Core Definition
/// Applies a unary operation to each projected element and writes one result per input element. It
/// accepts a writable output iterator and does not grow raw buffers by itself.
//! Parameters and Return Value
/// Input. Supply sufficient destination space or an appending iterator, plus a compatible operation
/// and optional projection.
/// Outcome. Returns input and output positions after the transformed range. A non-borrowed input
/// range yields a dangling marker for the input position.
//# Complete example  Guide/01-Foundations/Examples/1_04_10-std-ranges-transform.cpp

//! ================================================================
//! [1.04.11] std::erase_if
/// Header / Library  <vector> · C++20 standard library. Other containers declare their own
/// overloads.
///
//! Signature / Prototype
/// template<class T, class Allocator, class Predicate>
///   constexpr typename vector<T, Allocator>::size_type
///     erase_if(vector<T, Allocator>& c, Predicate pred);
///
//! Core Definition
/// Removes the vector elements for which the predicate is true, compacts survivors and shrinks the
/// size. The vector overload has linear complexity and preserves the order of surviving elements.
//! Parameters and Return Value
/// Input. Pass a mutable vector and a predicate valid for its elements. The predicate must not
/// mutate the examined element.
/// Outcome. Returns the number erased. Do not retain affected iterators or assume a
/// still-addressable position represents the same logical element.
//# Complete example  Guide/01-Foundations/Examples/1_04_11-std-erase-if.cpp

//! Numeric Algorithms

//! ================================================================
//! [1.04.12] std::accumulate
/// Header / Library  <numeric> · C++ standard library. constexpr in C++20.
///
//! Signature / Prototype
/// template<class InputIterator, class T>
///   constexpr T accumulate(InputIterator first, InputIterator last, T init);
/// template<class InputIterator, class T, class BinaryOperation>
///   constexpr T accumulate(InputIterator first, InputIterator last, T init,
///                          BinaryOperation binary_op);
///
//! Core Definition
/// Performs a left fold in input order. Since C++20, each step moves the accumulator into the
/// binary operation or plus expression. The initial value establishes the accumulator and result
/// type.
//! Parameters and Return Value
/// Input. Pass a valid range, intentional initial type and optional operation.
/// Outcome. Returns the final T. Use a wide enough type and an operation whose arithmetic can
/// handle the entire range.
//# Complete example  Guide/01-Foundations/Examples/1_04_12-std-accumulate.cpp

//! ================================================================
//! [1.04.13] std::reduce
/// Header / Library  <numeric> · C++17 standard library. Selected C++20 non-policy overload.
///
//! Signature / Prototype
/// template<class InputIterator, class T>
///   constexpr T reduce(InputIterator first, InputIterator last, T init);
///
//! Core Definition
/// Combines input elements and the initial value with generalized summation. The grouping and
/// operand order can differ from input order. The shown overload uses addition.
//! Parameters and Return Value
/// Input. Supply a range and initial value. Use operations and value ranges for which allowed
/// reassociations preserve the required result.
/// Outcome. Returns a T. Floating-point rounding can vary with grouping. The shown overload has no
/// execution-policy argument.
//# Complete example  Guide/01-Foundations/Examples/1_04_13-std-reduce.cpp

//! ================================================================
//! [1.04.14] std::transform_reduce
/// Header / Library  <numeric> · C++17 standard library. Selected C++20 non-policy overload.
///
//! Signature / Prototype
/// template<class InputIterator, class T, class BinaryOperation, class UnaryOperation>
///   constexpr T transform_reduce(InputIterator first, InputIterator last, T init,
///                                BinaryOperation binary_op, UnaryOperation unary_op);
///
//! Core Definition
/// Applies a unary transformation and reduces its outputs without requiring a caller-side
/// intermediate array. Reduction allows unspecified grouping and ordering.
//! Parameters and Return Value
/// Input. Supply the valid range, identity or initial value and compatible operations. Keep
/// callbacks free of sequencing dependencies.
/// Outcome. Returns T. Handle overflow and floating-point reproducibility separately from algorithm
/// choice.
//# Complete example  Guide/01-Foundations/Examples/1_04_14-std-transform-reduce.cpp

//! ================================================================
//! [1.04.15] std::exclusive_scan
/// Header / Library  <numeric> · C++17 standard library. Selected C++20 non-policy overload.
///
//! Signature / Prototype
/// template<class InputIterator, class OutputIterator, class T>
///   constexpr OutputIterator exclusive_scan(InputIterator first, InputIterator last,
///                                           OutputIterator result, T init);
///
//! Core Definition
/// Writes the reduction of the initial value and the input prefix strictly before each position.
/// The first output equals init. The default operation is addition and grouping can differ from a
/// strict left fold.
//! Parameters and Return Value
/// Input. Supply a valid input range and destination for the same number of outputs.
/// Outcome. Returns the past-the-end output iterator. Use an arithmetic type that can represent the
/// prefix totals.
//# Complete example  Guide/01-Foundations/Examples/1_04_15-std-exclusive-scan.cpp

//! Lazy Range Views

//! ================================================================
//! [1.04.16] std::views::iota
/// Header / Library  <ranges> · C++20 standard library
///
//! Signature / Prototype
/// // Customization point object with unspecified type
/// // Selected call form: std::views::iota(first, bound)
///
//! Core Definition
/// Produces an iota_view by incrementing from an initial value toward a bound. The view generates
/// elements on demand. The one-argument form can express an unbounded range.
//! Parameters and Return Value
/// Input. Supply a starting value and, for a bounded range, a compatible reachable bound.
/// Outcome. Returns an iota_view. Limit consumption of an unbounded view and keep increments within
/// valid arithmetic.
//# Complete example  Guide/01-Foundations/Examples/1_04_16-std-views-iota.cpp

//! ================================================================
//! [1.04.17] std::views::filter
/// Header / Library  <ranges> · C++20 standard library
///
//! Signature / Prototype
/// // Range adaptor object with unspecified type
/// // Call forms: std::views::filter(range, pred), range | std::views::filter(pred)
///
//! Core Definition
/// Builds a view that walks its underlying range until its predicate accepts an element. A filter
/// over a forward range can cache its initial match. It can rescan later elements as consumers
/// advance.
//! Parameters and Return Value
/// Input. Supply a viewable range and a compatible predicate. Respect underlying invalidation and
/// predicate lifetime rules.
/// Outcome. Returns a filter view. Mutating a selected element so it no longer passes the predicate
/// can violate the view contract.
//# Complete example  Guide/01-Foundations/Examples/1_04_17-std-views-filter.cpp

//! ================================================================
//! [1.04.18] std::views::transform
/// Header / Library  <ranges> · C++20 standard library
///
//! Signature / Prototype
/// // Range adaptor object with unspecified type
/// // Call forms: std::views::transform(range, f), range | std::views::transform(f)
///
//! Core Definition
/// Adapts dereference to apply a callable to each underlying element. Results are evaluated on
/// access and are generally not cached or materialized.
//! Parameters and Return Value
/// Input. Provide a compatible callable and a viewable range. Keep borrowed state alive and use a
/// callable satisfying the semantic constraints of the view.
/// Outcome. Returns a transform view. Reference results inherit the lifetime constraints of the
/// callable and source elements.
//# Complete example  Guide/01-Foundations/Examples/1_04_18-std-views-transform.cpp

//! ================================================================
//! [1.04.19] std::views::take
/// Header / Library  <ranges> · C++20 standard library
///
//! Signature / Prototype
/// // Range adaptor object with unspecified type
/// // Call forms: std::views::take(range, n), range | std::views::take(n)
///
//! Core Definition
/// Limits traversal to the first n elements or the source's end, whichever arrives first. The
/// resulting representation can specialize for the input range.
//! Parameters and Return Value
/// Input. Provide a viewable range and a nonnegative count representable as its difference type.
/// Outcome. Returns a range adaptor result that is safe to iterate while its underlying sources
/// remain valid.
//# Complete example  Guide/01-Foundations/Examples/1_04_19-std-views-take.cpp
