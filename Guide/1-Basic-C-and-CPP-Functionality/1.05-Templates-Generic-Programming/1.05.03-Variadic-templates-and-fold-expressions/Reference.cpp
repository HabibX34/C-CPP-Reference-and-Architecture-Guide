//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.03] Variadic templates and fold expressions
//! ============================================================================
/// Index category: Template Definitions and Constraints
/// Header / Library: C++ core language. Fold expressions since C++17.

//! Signature / Prototype
/// template<class... Ts>
/// constexpr bool all_ready(Ts... values);

//! Definition and cost
/// A parameter pack represents zero or more arguments. A fold expands an operator over the pack.
/// Built-in logical conjunction short-circuits in evaluation order and its empty fold is true.

//! Parameters, return value and failure states
/// Input. Supply operands convertible as required by the operation. Parenthesize the fold
/// expression.
/// Outcome. The shown fold returns bool. Ill-formed operand expressions can prevent instantiation
/// even if evaluation would short-circuit.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_03
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.03-Variadic-templates-and-fold-expressions/Example.cpp
