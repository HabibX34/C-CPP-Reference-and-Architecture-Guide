//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.03] std::deque
//! ============================================================================
/// Index category: Sequence Containers
/// Header / Library: <deque> · C++ standard library

//! Signature / Prototype
/// template<class T, class Allocator = allocator<T>> class deque;
/// void push_front(const T& x);
/// void push_back(const T& x);
/// void pop_front();

//! Definition and cost
/// A double-ended sequence with random access. Constant-time end insertion can invalidate
/// iterators while preserving references to existing elements. Middle insertion can invalidate
/// both.

//! Parameters, return value and failure states
/// Input. Insert elements at either end. Use front or pop_front only when nonempty.
/// Outcome. Provides indexed access without a contiguous buffer guarantee. Allocation and element
/// construction can throw.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_03
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.03-std-deque/Example.cpp
