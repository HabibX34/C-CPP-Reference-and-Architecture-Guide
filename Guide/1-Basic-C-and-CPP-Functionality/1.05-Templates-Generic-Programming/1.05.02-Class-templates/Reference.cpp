//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.02] Class templates
//! ============================================================================
/// Index category: Template Definitions and Constraints
/// Header / Library: C++ core language

//! Signature / Prototype
/// template<class T, auto Capacity>
/// struct FixedBuffer;

//! Definition and cost
/// Defines a family of types. Types and non-type template parameters can affect member layout and
/// overloads. Distinct arguments can produce distinct types.

//! Parameters, return value and failure states
/// Input. Provide template arguments that meet the parameter constraints. A constant template
/// argument must satisfy the relevant language rules.
/// Outcome. Specializing the template names a type. Instantiation can fail if a required
/// definition is ill-formed.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_02
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.02-Class-templates/Example.cpp
