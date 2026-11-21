//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.02] std::end
//! ============================================================================
/// <iterator> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Obtains the past-the-end iterator or pointer. The sentinel is useful for stopping and for valid
/// subtraction on supported iterator categories.
//! Parameters and outcome
/// Input. Provide a compatible container or a bounded built-in array.
/// Outcome. The result denotes the range boundary. Dereferencing it is invalid.
/// Language  C++20

//# Standalone source

#include <iterator>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const int values[]{2, 4, 6};
    //# [1.04.02] std::end: Obtains the past-the-end iterator or pointer. The sentinel is useful for
    //# stopping and for valid subtraction on supported iterator categories.
    return std::end(values) - std::begin(values) == 3 ? 0 : 1;
}
