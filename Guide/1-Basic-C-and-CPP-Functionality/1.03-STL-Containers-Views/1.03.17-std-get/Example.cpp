//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.17] std::get
//! ============================================================================
/// <tuple> · C++ standard library. Selected tuple overloads.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Selects a tuple element at compile time. These lvalue overloads preserve reference access and
/// const qualification according to the element type. Other families, such as variant, have
/// different error contracts.
//! Parameters and outcome
/// Input. Provide an in-range compile-time index and a tuple. The by-type forms require exactly one
/// matching element type.
/// Outcome. Returns a reference into the tuple. An invalid index makes the program ill-formed.
/// Language  C++20

//# Standalone source

#include <tuple>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    auto state = std::tuple{3, false};
    //# [1.03.17] std::get: Selects a tuple element at compile time. These lvalue overloads preserve
    //# reference access and const qualification according to the element type. Other families, such
    //# as variant, have different error contracts.
    std::get<1>(state) = true;
    return std::get<0>(state) == 3 && std::get<1>(state) ? 0 : 1;
}
