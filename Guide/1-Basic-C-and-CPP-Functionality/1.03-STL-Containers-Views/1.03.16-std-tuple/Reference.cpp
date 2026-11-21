//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.16] std::tuple
//! ============================================================================
/// Index category: Product Types
/// Header / Library: <tuple> · C++11 standard library

//! Signature / Prototype
/// template<class... Types> class tuple;

//! Definition and cost
/// A fixed-size heterogeneous product whose elements are part of the object, unless an element
/// type is itself a reference or handle. Its layout is an implementation detail.

//! Parameters, return value and failure states
/// Input. Provide a sequence of element types or values from which class template argument
/// deduction can derive them.
/// Outcome. Access by position, by a unique type where supported, or by structured binding.
/// Construction can propagate element exceptions.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_16
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.16-std-tuple/Example.cpp
