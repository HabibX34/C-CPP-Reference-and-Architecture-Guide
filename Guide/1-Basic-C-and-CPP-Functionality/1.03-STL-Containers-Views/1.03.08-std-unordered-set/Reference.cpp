//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.08] std::unordered_set
//! ============================================================================
/// Index category: Ordered and Hashed Lookup
/// Header / Library: <unordered_set> · C++11 standard library

//! Signature / Prototype
/// template<class Key, class Hash = hash<Key>, class Pred = equal_to<Key>,
///          class Allocator = allocator<Key>> class unordered_set;
/// bool contains(const key_type& x) const;

//! Definition and cost
/// Stores unique hash keys with average constant-time membership tests. Adversarial collision
/// patterns can degrade lookup. Bucket reorganization can invalidate iterators.

//! Parameters, return value and failure states
/// Input. Keep key equality and hashing consistent. Use contains when you only need membership.
/// Outcome. contains returns false on absence and can propagate exceptions from supplied hashing
/// or equality.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_08
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.08-std-unordered-set/Example.cpp
