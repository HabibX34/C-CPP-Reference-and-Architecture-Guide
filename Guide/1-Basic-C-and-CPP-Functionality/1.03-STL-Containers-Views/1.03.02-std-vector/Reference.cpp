//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.02] std::vector
//! ============================================================================
/// Index category: Sequence Containers
/// Header / Library: <vector> · C++ standard library

//! Signature / Prototype
/// template<class T, class Allocator = allocator<T>> class vector;
/// constexpr void reserve(size_type n);
/// constexpr void push_back(const T& x);
/// constexpr void push_back(T&& x);

//! Definition and cost
/// A growable contiguous sequence for ordinary element types. vector<bool> is a specialized
/// representation. Reallocation invalidates all iterators, pointers and references into the old
/// storage.

//! Parameters, return value and failure states
/// Input. reserve requests a capacity and leaves size unchanged. Insert constructed elements with
/// push_back or emplace_back.
/// Outcome. A reserve request beyond max_size can throw length_error. Allocation and element
/// operations can throw. Insertion without reallocation still invalidates affected positions,
/// including the old end.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_02
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.02-std-vector/Example.cpp
