//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.01] Function templates
//! ============================================================================
/// Index category: Template Definitions and Constraints
/// Header / Library: C++ core language

//! Signature / Prototype
/// template<class T>
/// constexpr T smaller(T a, T b);

//! Definition and cost
/// Defines a family of functions. Overload resolution considers deduction, constraints,
/// conversions and ordering. In the declaration shown, both by-value parameters deduce the same
/// T.

//! Parameters, return value and failure states
/// Input. Supply compatible arguments or explicitly select T. Define the template at its
/// instantiation site or provide the needed explicit instantiation.
/// Outcome. The specialization returns T. Unsatisfied deduction or constraints can remove a
/// candidate. Errors in the selected function body can make compilation fail.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_01
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.01-Function-templates/Example.cpp
