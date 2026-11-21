//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.05] std::map
//! ============================================================================
/// Index category: Ordered and Hashed Lookup
/// Header / Library: <map> · C++ standard library

//! Signature / Prototype
/// template<class Key, class T, class Compare = less<Key>,
///          class Allocator = allocator<pair<const Key, T>>> class map;
/// iterator find(const key_type& x);
/// const_iterator find(const key_type& x) const;

//! Definition and cost
/// An ordered key-value container with unique keys under comparator equivalence. The standard
/// guarantees logarithmic lookup. It does not require a particular tree representation.

//! Parameters, return value and failure states
/// Input. Supply a strict weak ordering. Use find for a lookup that does not insert. operator[]
/// can insert a missing key with a value-initialized mapped object.
/// Outcome. find returns end on absence. Erase invalidates references and iterators to the erased
/// elements.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_05
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.05-std-map/Example.cpp
