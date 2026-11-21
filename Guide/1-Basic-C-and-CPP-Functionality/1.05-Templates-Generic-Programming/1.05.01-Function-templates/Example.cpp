//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.01] Function templates
//! ============================================================================
/// C++ core language
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Defines a family of functions. Overload resolution considers deduction, constraints, conversions
/// and ordering. In the declaration shown, both by-value parameters deduce the same T.
//! Parameters and outcome
/// Input. Supply compatible arguments or explicitly select T. Define the template at its
/// instantiation site or provide the needed explicit instantiation.
/// Outcome. The specialization returns T. Unsatisfied deduction or constraints can remove a
/// candidate. Errors in the selected function body can make compilation fail.
/// Language  C++20

//# Standalone source

template <class T> constexpr T smaller(T a, T b) {
    return b < a ? b : a;
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    static_assert(smaller(5, 3) == 3);
    return smaller(5.0, 3.0) == 3.0 ? 0 : 1;
}
