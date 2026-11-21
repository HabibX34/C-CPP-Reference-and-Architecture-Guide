//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.04] Template specialization and deduction
//! ============================================================================
/// Index category: Template Definitions and Constraints
/// Header / Library: C++ core language

//! Signature / Prototype
/// template<class T> struct BufferKind;
/// template<class T> struct BufferKind<T*>;

//! Definition and cost
/// Partial specialization supplies a more specific class or variable template pattern. Class
/// template argument deduction instead derives arguments at a construction site. Function
/// templates use overloads and can also have explicit specializations.

//! Parameters, return value and failure states
/// Input. Define a primary template and a well-formed more-specialized pattern. Competing partial
/// matches must resolve unambiguously.
/// Outcome. The selected specialization defines the instantiated type. A constructor or deduction
/// guide can determine a separate class template's arguments.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_04
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.04-Template-specialization-and-deduction/Example.cpp
