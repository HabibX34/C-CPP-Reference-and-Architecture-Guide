//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.01] std::begin
//! ============================================================================
/// <iterator> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Obtains the first iterator or array pointer. The shown container overloads delegate to the
/// matching begin member and preserve constness.
//! Parameters and outcome
/// Input. Provide a compatible container or a bounded built-in array.
/// Outcome. The result equals end for an empty container. Dereference only when the range contains
/// an element.
/// Language  C++20

//# Standalone source

#include <iterator>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const int data[]{3, 5, 7};
    //# [1.04.01] std::begin: Obtains the first iterator or array pointer. The shown container
    //# overloads delegate to the matching begin member and preserve constness.
    return *std::begin(data) == 3 ? 0 : 1;
}
