//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.07] std::unordered_map
//! ============================================================================
/// Index category: Ordered and Hashed Lookup
/// Header / Library: <unordered_map> · C++11 standard library

//! Signature / Prototype
/// template<class Key, class T, class Hash = hash<Key>,
///          class Pred = equal_to<Key>,
///          class Allocator = allocator<pair<const Key, T>>> class unordered_map;
/// void reserve(size_type n);

//! Definition and cost
/// Associates keys with values through hashing and buckets. Average lookup is constant time and
/// worst-case lookup is linear. Rehashing invalidates iterators while preserving pointers and
/// references to surviving elements.

//! Parameters, return value and failure states
/// Input. Equivalent keys must hash equally. reserve plans capacity for an element count using
/// the current maximum load factor.
/// Outcome. Lookup can fail normally. Mutation can allocate and throw. Keep deterministic
/// iteration order in a separate representation if required.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_07
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.07-std-unordered-map/Example.cpp
