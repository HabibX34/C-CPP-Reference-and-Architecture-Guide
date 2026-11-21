//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.09] std::stack
//! ============================================================================
/// Index category: Container Adaptors
/// Header / Library: <stack> · C++ standard library

//! Signature / Prototype
/// template<class T, class Container = deque<T>> class stack;
/// reference top();
/// const_reference top() const;
/// void pop();

//! Definition and cost
/// A last-in, first-out adaptor over a sequence with back, push_back and pop_back operations. It
/// hides iteration so callers use stack semantics.

//! Parameters, return value and failure states
/// Input. Push values with push or emplace. Require a nonempty stack before top or pop.
/// Outcome. top borrows the last element. pop destroys it and returns void.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_09
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.09-std-stack/Example.cpp
