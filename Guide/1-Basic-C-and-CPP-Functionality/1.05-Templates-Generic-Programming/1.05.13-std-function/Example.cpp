//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.13] std::function
//! ============================================================================
/// <functional> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Type-erases a copyable callable behind a fixed function signature. A target can be stored inline
/// or allocated depending on its type and the implementation.
//! Parameters and outcome
/// Input. Supply a copyable compatible target. Keep borrowed captures valid through every
/// invocation.
/// Outcome. Returns R on invocation. An empty wrapper throws bad_function_call. Target exceptions
/// propagate.
/// Language  C++20

//# Standalone source

#include <functional>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const int factor = 4;
    //# [1.05.13] std::function: Type-erases a copyable callable behind a fixed function signature. A
    //# target can be stored inline or allocated depending on its type and the implementation.
    std::function<int(int)> scale = [factor](int n) { return n * factor; };
    return scale && scale(3) == 12 ? 0 : 1;
}
