//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.03] Variadic templates and fold expressions
//! ============================================================================
/// C++ core language. Fold expressions since C++17.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A parameter pack represents zero or more arguments. A fold expands an operator over the pack.
/// Built-in logical conjunction short-circuits in evaluation order and its empty fold is true.
//! Parameters and outcome
/// Input. Supply operands convertible as required by the operation. Parenthesize the fold
/// expression.
/// Outcome. The shown fold returns bool. Ill-formed operand expressions can prevent instantiation
/// even if evaluation would short-circuit.
/// Language  C++20

//# Standalone source

template <class... Ts> constexpr bool all_ready(Ts... values) {
    return (static_cast<bool>(values) && ...);
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    static_assert(all_ready());
    static_assert(all_ready(true, 1, true));
    return all_ready(true, false, true) ? 1 : 0;
}
