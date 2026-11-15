//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03] STL Containers & Views
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

/// Choose storage by required ordering, lookup and invalidation behavior. An iterator, reference,
/// pointer or view can become invalid while its container still exists. Reserve only when the
/// expected size and lifetime justify the memory.

//! Sequence Containers

//! ================================================================
//! [1.03.01] std::array
/// Header / Library  <array> · C++11 standard library
///
//! Signature / Prototype
/// template<class T, size_t N> struct array;
/// constexpr T* data() noexcept;
/// constexpr const T* data() const noexcept;
/// constexpr size_type size() const noexcept;
///
//! Core Definition
/// An aggregate with a compile-time extent and contiguous element storage. Elements belong directly
/// to the object. Copy and assignment work element by element.
//! Parameters and Return Value
/// Input. Supply element type T and extent N. Use value initialization when elements must start
/// initialized.
/// Outcome. size returns N. at checks bounds and can throw out_of_range. Indexing, front and back
/// require a valid element.
//# Complete example  Guide/01-Foundations/Examples/1_03_01-std-array.cpp

//! ================================================================
//! [1.03.02] std::vector
/// Header / Library  <vector> · C++ standard library
///
//! Signature / Prototype
/// template<class T, class Allocator = allocator<T>> class vector;
/// constexpr void reserve(size_type n);
/// constexpr void push_back(const T& x);
/// constexpr void push_back(T&& x);
///
//! Core Definition
/// A growable contiguous sequence for ordinary element types. vector<bool> is a specialized
/// representation. Reallocation invalidates all iterators, pointers and references into the old
/// storage.
//! Parameters and Return Value
/// Input. reserve requests a capacity and leaves size unchanged. Insert constructed elements with
/// push_back or emplace_back.
/// Outcome. A reserve request beyond max_size can throw length_error. Allocation and element
/// operations can throw. Insertion without reallocation still invalidates affected positions,
/// including the old end.
//# Complete example  Guide/01-Foundations/Examples/1_03_02-std-vector.cpp

//! ================================================================
//! [1.03.03] std::deque
/// Header / Library  <deque> · C++ standard library
///
//! Signature / Prototype
/// template<class T, class Allocator = allocator<T>> class deque;
/// void push_front(const T& x);
/// void push_back(const T& x);
/// void pop_front();
///
//! Core Definition
/// A double-ended sequence with random access. Constant-time end insertion can invalidate iterators
/// while preserving references to existing elements. Middle insertion can invalidate both.
//! Parameters and Return Value
/// Input. Insert elements at either end. Use front or pop_front only when nonempty.
/// Outcome. Provides indexed access without a contiguous buffer guarantee. Allocation and element
/// construction can throw.
//# Complete example  Guide/01-Foundations/Examples/1_03_03-std-deque.cpp

//! ================================================================
//! [1.03.04] std::list
/// Header / Library  <list> · C++ standard library
///
//! Signature / Prototype
/// template<class T, class Allocator = allocator<T>> class list;
/// iterator erase(const_iterator position);
///
//! Core Definition
/// A linked sequence with bidirectional traversal and stable iterators to elements that remain
/// present. Insertion and erasure at a known position avoid relocating other elements. Node
/// allocation and pointer traversal affect locality.
//! Parameters and Return Value
/// Input. Pass a dereferenceable iterator from the correct list to erase. Splicing between lists
/// requires compatible allocators.
/// Outcome. erase returns an iterator to the following element or end. Iterators to the erased
/// element are invalid.
//# Complete example  Guide/01-Foundations/Examples/1_03_04-std-list.cpp

//! Ordered and Hashed Lookup

//! ================================================================
//! [1.03.05] std::map
/// Header / Library  <map> · C++ standard library
///
//! Signature / Prototype
/// template<class Key, class T, class Compare = less<Key>,
///          class Allocator = allocator<pair<const Key, T>>> class map;
/// iterator find(const key_type& x);
/// const_iterator find(const key_type& x) const;
///
//! Core Definition
/// An ordered key-value container with unique keys under comparator equivalence. The standard
/// guarantees logarithmic lookup. It does not require a particular tree representation.
//! Parameters and Return Value
/// Input. Supply a strict weak ordering. Use find for a lookup that does not insert. operator[] can
/// insert a missing key with a value-initialized mapped object.
/// Outcome. find returns end on absence. Erase invalidates references and iterators to the erased
/// elements.
//# Complete example  Guide/01-Foundations/Examples/1_03_05-std-map.cpp

//! ================================================================
//! [1.03.06] std::set
/// Header / Library  <set> · C++ standard library
///
//! Signature / Prototype
/// template<class Key, class Compare = less<Key>,
///          class Allocator = allocator<Key>> class set;
/// pair<iterator, bool> insert(const value_type& x);
///
//! Core Definition
/// Stores one value per equivalence class in sorted order. Equivalence derives from the comparator,
/// which can differ from operator==. The value serves as the key and is immutable through the set
/// iterator.
//! Parameters and Return Value
/// Input. Supply a strict weak ordering. insert copies the value in the shown overload.
/// Outcome. Returns the location and whether insertion happened. Allocation and comparison can
/// throw.
//# Complete example  Guide/01-Foundations/Examples/1_03_06-std-set.cpp

//! ================================================================
//! [1.03.07] std::unordered_map
/// Header / Library  <unordered_map> · C++11 standard library
///
//! Signature / Prototype
/// template<class Key, class T, class Hash = hash<Key>,
///          class Pred = equal_to<Key>,
///          class Allocator = allocator<pair<const Key, T>>> class unordered_map;
/// void reserve(size_type n);
///
//! Core Definition
/// Associates keys with values through hashing and buckets. Average lookup is constant time and
/// worst-case lookup is linear. Rehashing invalidates iterators while preserving pointers and
/// references to surviving elements.
//! Parameters and Return Value
/// Input. Equivalent keys must hash equally. reserve plans capacity for an element count using the
/// current maximum load factor.
/// Outcome. Lookup can fail normally. Mutation can allocate and throw. Keep deterministic iteration
/// order in a separate representation if required.
//# Complete example  Guide/01-Foundations/Examples/1_03_07-std-unordered-map.cpp

//! ================================================================
//! [1.03.08] std::unordered_set
/// Header / Library  <unordered_set> · C++11 standard library
///
//! Signature / Prototype
/// template<class Key, class Hash = hash<Key>, class Pred = equal_to<Key>,
///          class Allocator = allocator<Key>> class unordered_set;
/// bool contains(const key_type& x) const;
///
//! Core Definition
/// Stores unique hash keys with average constant-time membership tests. Adversarial collision
/// patterns can degrade lookup. Bucket reorganization can invalidate iterators.
//! Parameters and Return Value
/// Input. Keep key equality and hashing consistent. Use contains when you only need membership.
/// Outcome. contains returns false on absence and can propagate exceptions from supplied hashing or
/// equality.
//# Complete example  Guide/01-Foundations/Examples/1_03_08-std-unordered-set.cpp

//! Container Adaptors

//! ================================================================
//! [1.03.09] std::stack
/// Header / Library  <stack> · C++ standard library
///
//! Signature / Prototype
/// template<class T, class Container = deque<T>> class stack;
/// reference top();
/// const_reference top() const;
/// void pop();
///
//! Core Definition
/// A last-in, first-out adaptor over a sequence with back, push_back and pop_back operations. It
/// hides iteration so callers use stack semantics.
//! Parameters and Return Value
/// Input. Push values with push or emplace. Require a nonempty stack before top or pop.
/// Outcome. top borrows the last element. pop destroys it and returns void.
//# Complete example  Guide/01-Foundations/Examples/1_03_09-std-stack.cpp

//! ================================================================
//! [1.03.10] std::queue
/// Header / Library  <queue> · C++ standard library
///
//! Signature / Prototype
/// template<class T, class Container = deque<T>> class queue;
/// reference front();
/// const_reference front() const;
/// void pop();
///
//! Core Definition
/// A first-in, first-out adaptor. With the default deque, insertion and removal operate at
/// different ends. Concurrent shared access requires synchronization.
//! Parameters and Return Value
/// Input. Push values at the back. Require a nonempty queue before front or pop.
/// Outcome. front borrows the earliest element. Copy or move any value you need before popping.
//# Complete example  Guide/01-Foundations/Examples/1_03_10-std-queue.cpp

//! ================================================================
//! [1.03.11] std::priority_queue
/// Header / Library  <queue> · C++ standard library
///
//! Signature / Prototype
/// template<class T, class Container = vector<T>,
///          class Compare = less<typename Container::value_type>>
///   class priority_queue;
/// const_reference top() const;
/// void pop();
///
//! Core Definition
/// A heap adaptor exposing the element with highest priority under its comparator. The default
/// comparator makes the largest value appear first. Top access is constant time and ordinary
/// insertion and removal use logarithmic heap operations.
//! Parameters and Return Value
/// Input. Supply a strict weak ordering and require a nonempty queue before top or pop.
/// Outcome. top returns a const reference. Equal priority does not guarantee FIFO order. Add a
/// sequence number to the comparison if that order matters.
//# Complete example  Guide/01-Foundations/Examples/1_03_11-std-priority-queue.cpp

//! Text and Borrowed Ranges

//! ================================================================
//! [1.03.12] std::string
/// Header / Library  <string> · C++ standard library
///
//! Signature / Prototype
/// using string = basic_string<char>;
/// constexpr const charT* c_str() const noexcept;
/// constexpr charT* data() noexcept;
/// constexpr size_type size() const noexcept;
///
//! Core Definition
/// Owns a contiguous sequence of characters plus a trailing null. The sequence can contain embedded
/// nulls and can store arbitrary bytes. A small-string representation is an implementation choice.
//! Parameters and Return Value
/// Input. Supply the explicit byte length when embedded nulls matter. Use data and size for a
/// bounded byte interface.
/// Outcome. c_str borrows a null-terminated representation. Modifying the owner can invalidate
/// addresses, and C-string consumers stop at the first null.
//# Complete example  Guide/01-Foundations/Examples/1_03_12-std-string.cpp

//! ================================================================
//! [1.03.13] std::string_view
/// Header / Library  <string_view> · C++17 standard library
///
//! Signature / Prototype
/// using string_view = basic_string_view<char>;
/// constexpr basic_string_view(const charT* str, size_type len);
/// constexpr const_pointer data() const noexcept;
/// constexpr size_type size() const noexcept;
///
//! Core Definition
/// Borrows a character range without owning or copying its storage. A substring view need not end
/// at a null terminator. Passing or returning a view does not extend its source's lifetime.
//! Parameters and Return Value
/// Input. Provide a valid character range that outlives every access. Use the length-taking
/// overload when the source is not a C string.
/// Outcome. data and size describe the range. The shown constructor borrows bytes and leaves
/// ownership with the caller.
//# Complete example  Guide/01-Foundations/Examples/1_03_13-std-string-view.cpp

//! ================================================================
//! [1.03.14] std::span
/// Header / Library  <span> · C++20 standard library
///
//! Signature / Prototype
/// template<class ElementType, size_t Extent = dynamic_extent> class span;
/// constexpr pointer data() const noexcept;
/// constexpr size_type size() const noexcept;
/// constexpr size_type size_bytes() const noexcept;
///
//! Core Definition
/// Borrows contiguous elements. A fixed extent records size in the type and a dynamic extent
/// carries it at runtime. Neither form extends object lifetime or provides general C++20 bounds
/// checks.
//! Parameters and Return Value
/// Input. Supply compatible live contiguous storage and respect the extent. span<const T> expresses
/// read-only access through the view.
/// Outcome. data and size describe the elements. size_bytes gives the span's byte size. Index only
/// valid positions.
//# Complete example  Guide/01-Foundations/Examples/1_03_14-std-span.cpp

//! Product Types

//! ================================================================
//! [1.03.15] std::pair
/// Header / Library  <utility> · C++ standard library
///
//! Signature / Prototype
/// template<class T1, class T2> struct pair;
/// // Public data members
/// T1 first;
/// T2 second;
///
//! Core Definition
/// Holds two values with independent types. Copy, move and comparison depend on the element types
/// and selected operations. A pair supports structured binding.
//! Parameters and Return Value
/// Input. Provide compatible element values. Name a domain struct when a positional pair obscures
/// meaning.
/// Outcome. Access through first and second or bind the elements. Reference element types retain
/// their referent lifetime requirements.
//# Complete example  Guide/01-Foundations/Examples/1_03_15-std-pair.cpp

//! ================================================================
//! [1.03.16] std::tuple
/// Header / Library  <tuple> · C++11 standard library
///
//! Signature / Prototype
/// template<class... Types> class tuple;
///
//! Core Definition
/// A fixed-size heterogeneous product whose elements are part of the object, unless an element type
/// is itself a reference or handle. Its layout is an implementation detail.
//! Parameters and Return Value
/// Input. Provide a sequence of element types or values from which class template argument
/// deduction can derive them.
/// Outcome. Access by position, by a unique type where supported, or by structured binding.
/// Construction can propagate element exceptions.
//# Complete example  Guide/01-Foundations/Examples/1_03_16-std-tuple.cpp

//! ================================================================
//! [1.03.17] std::get
/// Header / Library  <tuple> · C++ standard library. Selected tuple overloads.
///
//! Signature / Prototype
/// template<size_t I, class... Types>
///   constexpr tuple_element_t<I, tuple<Types...>>&
///     get(tuple<Types...>& t) noexcept;
/// template<size_t I, class... Types>
///   constexpr const tuple_element_t<I, tuple<Types...>>&
///     get(const tuple<Types...>& t) noexcept;
///
//! Core Definition
/// Selects a tuple element at compile time. These lvalue overloads preserve reference access and
/// const qualification according to the element type. Other families, such as variant, have
/// different error contracts.
//! Parameters and Return Value
/// Input. Provide an in-range compile-time index and a tuple. The by-type forms require exactly one
/// matching element type.
/// Outcome. Returns a reference into the tuple. An invalid index makes the program ill-formed.
//# Complete example  Guide/01-Foundations/Examples/1_03_17-std-get.cpp

//! Optional Values, Alternatives and Errors

//! ================================================================
//! [1.03.18] std::optional
/// Header / Library  <optional> · C++17 standard library
///
//! Signature / Prototype
/// template<class T> class optional;
/// constexpr bool has_value() const noexcept;
/// constexpr T& value() &;
///
//! Core Definition
/// Contains either one live T in its own storage or an empty state. The wrapper's storage is part
/// of the optional object. A contained T can allocate independently.
//! Parameters and Return Value
/// Input. Construct an engaged optional with a value or produce an empty result to represent
/// ordinary absence.
/// Outcome. has_value tests the state. value throws bad_optional_access when empty. Dereference
/// requires an engaged state.
//# Complete example  Guide/01-Foundations/Examples/1_03_18-std-optional.cpp

//! ================================================================
//! [1.03.19] std::variant
/// Header / Library  <variant> · C++17 standard library
///
//! Signature / Prototype
/// template<class... Types> class variant;
/// constexpr size_t index() const noexcept;
/// constexpr bool valueless_by_exception() const noexcept;
///
//! Core Definition
/// Owns a tagged alternative in its own storage. Some throwing operations that change alternatives
/// can leave it valueless. Assignment and visitation obey the requirements of the selected
/// alternatives.
//! Parameters and Return Value
/// Input. Supply alternative types and a value or explicit in-place alternative selection.
/// Outcome. index returns the active alternative or variant_npos if valueless. Use a checked access
/// or visit when the tag is not already established.
//# Complete example  Guide/01-Foundations/Examples/1_03_19-std-variant.cpp

//! ================================================================
//! [1.03.20] std::visit
/// Header / Library  <variant> · C++17 standard library. Explicit result type overload since C++20.
///
//! Signature / Prototype
/// template<class R, class Visitor, class... Variants>
///   constexpr R visit(Visitor&& vis, Variants&&... vars);
///
//! Core Definition
/// Dispatches a callable to the active alternative of each variant. The callable must be valid for
/// all possible alternative combinations and the result must satisfy the selected return contract.
//! Parameters and Return Value
/// Input. Supply a visitor and variants. The shown overload supplies the result type R explicitly.
/// Outcome. Returns the invoked result as R. A valueless argument causes bad_variant_access.
/// Visitor exceptions propagate.
//# Complete example  Guide/01-Foundations/Examples/1_03_20-std-visit.cpp

//! ================================================================
//! [1.03.21] std::expected
/// Header / Library  <expected> · C++23 standard library
///
//! Signature / Prototype
/// template<class T, class E> class expected;
/// constexpr explicit operator bool() const noexcept;
/// constexpr T& value() &;
/// constexpr E& error() & noexcept;
///
//! Core Definition
/// Represents a value or a typed error. The wrapper stores its active alternative directly. A void
/// value type can represent success without a payload.
//! Parameters and Return Value
/// Input. Construct a value on success or use unexpected to supply the error. Read error only in
/// the error state.
/// Outcome. Conversion to bool tests for a value. value throws bad_expected_access<E> on an error
/// for the shown applicable overload.
//# Complete example  Guide/01-Foundations/Examples/1_03_21-std-expected.cpp
