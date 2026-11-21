//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.06] std::set
//! ============================================================================
/// Index category: Ordered and Hashed Lookup
/// Header / Library: <set> · C++ standard library

//! Signature / Prototype
/// template<class Key, class Compare = less<Key>,
///          class Allocator = allocator<Key>> class set;
/// pair<iterator, bool> insert(const value_type& x);

//! Definition and cost
/// Stores one value per equivalence class in sorted order. Equivalence derives from the
/// comparator, which can differ from operator==. The value serves as the key and is immutable
/// through the set iterator.

//! Parameters, return value and failure states
/// Input. Supply a strict weak ordering. insert copies the value in the shown overload.
/// Outcome. Returns the location and whether insertion happened. Allocation and comparison can
/// throw.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_06
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.06-std-set/Example.cpp
