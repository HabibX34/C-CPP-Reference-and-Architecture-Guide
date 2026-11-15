//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.15] std::pair
//! ============================================================================
/// Index category: Product Types
/// Header / Library: <utility> · C++ standard library

//! Signature / Prototype
/// template<class T1, class T2> struct pair;
/// // Public data members
/// T1 first;
/// T2 second;

//! Definition and cost
/// Holds two values with independent types. Copy, move and comparison depend on the element types
/// and selected operations. A pair supports structured binding.

//! Parameters, return value and failure states
/// Input. Provide compatible element values. Name a domain struct when a positional pair obscures
/// meaning.
/// Outcome. Access through first and second or bind the elements. Reference element types retain
/// their referent lifetime requirements.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_15
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.15-std-pair/Example.cpp
