//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.09] assert
//! ============================================================================
/// <cassert> · C/C++ diagnostic macro
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// When enabled, checks a runtime expression. A failed assertion emits a diagnostic and aborts.
/// Defining NDEBUG before including the header disables evaluation of the assertion.
//! Parameters and outcome
/// Input. Pass an internal invariant without required side effects. Parenthesize an expression with
/// commas as needed for the macro.
/// Outcome. A true assertion continues. A disabled assertion has no runtime check, so normal error
/// handling must remain independent.
/// Language  C++20

//# Standalone source

#include <cassert>
#include <span>

int sum_pair(std::span<const int> pair) {
    //# [1.07.09] assert: When enabled, checks a runtime expression. A failed assertion emits a
    //# diagnostic and aborts. Defining NDEBUG before including the header disables evaluation of the
    //# assertion.
    assert(pair.size() == 2);
    return pair[0] + pair[1];
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const int sample[]{2, 3};
    const std::span<const int> input(sample);
    if (input.size() != 2)
        return 2;
    return sum_pair(input) == 5 ? 0 : 1;
}
