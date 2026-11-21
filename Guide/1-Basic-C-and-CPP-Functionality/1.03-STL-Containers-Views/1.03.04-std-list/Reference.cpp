//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.04] std::list
//! ============================================================================
/// Index category: Sequence Containers
/// Header / Library: <list> · C++ standard library

//! Signature / Prototype
/// template<class T, class Allocator = allocator<T>> class list;
/// iterator erase(const_iterator position);

//! Definition and cost
/// A linked sequence with bidirectional traversal and stable iterators to elements that remain
/// present. Insertion and erasure at a known position avoid relocating other elements. Node
/// allocation and pointer traversal affect locality.

//! Parameters, return value and failure states
/// Input. Pass a dereferenceable iterator from the correct list to erase. Splicing between lists
/// requires compatible allocators.
/// Outcome. erase returns an iterator to the following element or end. Iterators to the erased
/// element are invalid.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_04
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.04-std-list/Example.cpp
