//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.05] requires
//! ============================================================================
/// Index category: Template Definitions and Constraints
/// Header / Library: C++20 core language

//! Signature / Prototype
/// template<class T>
/// concept HasSize = requires(const T& x) { x.size(); };

//! Definition and cost
/// A requires-expression checks whether stated requirements are valid. A requires-clause
/// constrains a declaration. Within a templated context, an invalid dependent requirement
/// normally makes the requirement false.

//! Parameters, return value and failure states
/// Input. Use a requirement expression and choose whether to check syntax, a type, a noexcept
/// property or a nested constraint.
/// Outcome. A requires-expression yields a constant bool. A constrained candidate participates
/// only when its constraint is satisfied.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_05
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.05-requires/Example.cpp
