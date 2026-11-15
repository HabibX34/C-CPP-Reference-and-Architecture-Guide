//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.09] std::stack
//! ============================================================================
/// <stack> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A last-in, first-out adaptor over a sequence with back, push_back and pop_back operations. It
/// hides iteration so callers use stack semantics.
//! Parameters and outcome
/// Input. Push values with push or emplace. Require a nonempty stack before top or pop.
/// Outcome. top borrows the last element. pop destroys it and returns void.
/// Language  C++20

//# Standalone source

#include <stack>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.09] std::stack: A last-in, first-out adaptor over a sequence with back, push_back and
    //# pop_back operations. It hides iteration so callers use stack semantics.
    std::stack<int> undo;
    undo.push(1);
    undo.push(2);
    const int latest = undo.top();
    undo.pop();
    return latest == 2 && undo.top() == 1 ? 0 : 1;
}
