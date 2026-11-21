//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.14] std::move_only_function
//! ============================================================================
/// <functional> · C++23 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Type-erases a callable in a move-only wrapper. The specialization can express cv, ref and
/// noexcept properties. The unqualified specialization shown can hold a callable with a move-only
/// capture.
//! Parameters and outcome
/// Input. Provide a target compatible with the selected signature. Establish that the wrapper is
/// nonempty before calling.
/// Outcome. Returns the target's result. Calling an empty wrapper violates its precondition. A
/// target exception can propagate for the shown specialization.
/// Language  C++23

//# Standalone source

#include <functional>
#include <memory>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.05.14] std::move_only_function: Type-erases a callable in a move-only wrapper. The
    //# specialization can express cv, ref and noexcept properties. The unqualified specialization
    //# shown can hold a callable with a move-only capture.
    std::move_only_function<int()> task{[job = std::make_unique<int>(28)] { return *job; }};
    return task && task() == 28 ? 0 : 1;
}
