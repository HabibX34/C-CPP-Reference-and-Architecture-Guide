//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.11] noexcept
//! ============================================================================
/// C++ core language
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A nonthrowing exception specification changes the function contract. An exception that escapes a
/// nonthrowing function leads to termination. The noexcept expression examines its operand without
/// evaluating it.
//! Parameters and outcome
/// Input. Declare a function nonthrowing only when its failure policy and called operations support
/// that contract.
/// Outcome. The expression form is a compile-time bool. The specification does not catch exceptions
/// or convert them to status codes.
/// Language  C++20

//# Standalone source

//# [1.07.11] noexcept: A nonthrowing exception specification changes the function contract. An
//# exception that escapes a nonthrowing function leads to termination. The noexcept expression
//# examines its operand without evaluating it.
int rollback(int &pending) noexcept {
    pending = 0;
    return pending;
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    int pending = 3;
    static_assert(noexcept(rollback(pending)));
    return rollback(pending);
}
