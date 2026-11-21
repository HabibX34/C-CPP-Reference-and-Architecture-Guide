//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.11] std::priority_queue
//! ============================================================================
/// Index category: Container Adaptors
/// Header / Library: <queue> · C++ standard library

//! Signature / Prototype
/// template<class T, class Container = vector<T>,
///          class Compare = less<typename Container::value_type>>
///   class priority_queue;
/// const_reference top() const;
/// void pop();

//! Definition and cost
/// A heap adaptor exposing the element with highest priority under its comparator. The default
/// comparator makes the largest value appear first. Top access is constant time and ordinary
/// insertion and removal use logarithmic heap operations.

//! Parameters, return value and failure states
/// Input. Supply a strict weak ordering and require a nonempty queue before top or pop.
/// Outcome. top returns a const reference. Equal priority does not guarantee FIFO order. Add a
/// sequence number to the comparison if that order matters.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_11
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.11-std-priority-queue/Example.cpp
