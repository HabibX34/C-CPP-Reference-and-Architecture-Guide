//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.10] std::queue
//! ============================================================================
/// Index category: Container Adaptors
/// Header / Library: <queue> · C++ standard library

//! Signature / Prototype
/// template<class T, class Container = deque<T>> class queue;
/// reference front();
/// const_reference front() const;
/// void pop();

//! Definition and cost
/// A first-in, first-out adaptor. With the default deque, insertion and removal operate at
/// different ends. Concurrent shared access requires synchronization.

//! Parameters, return value and failure states
/// Input. Push values at the back. Require a nonempty queue before front or pop.
/// Outcome. front borrows the earliest element. Copy or move any value you need before popping.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_10
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.10-std-queue/Example.cpp
