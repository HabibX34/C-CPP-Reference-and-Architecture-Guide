//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.07] std::integral
//! ============================================================================
/// <concepts> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Constrains a type to the standard integral category. The category includes bool and character
/// types. Domain constraints can refine it further.
//! Parameters and outcome
/// Input. Supply a type. Remove reference qualification first when testing the referred-to value
/// type.
/// Outcome. Satisfied for integral types, including cv-qualified integral types. References and
/// enumeration types do not meet the concept.
/// Language  C++20

//# Standalone source

#include <concepts>

//# [1.05.07] std::integral: Constrains a type to the standard integral category. The category
//# includes bool and character types. Domain constraints can refine it further.
template <std::integral T> constexpr bool is_even(T value) {
    return value % 2 == 0;
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    static_assert(is_even(12));
    static_assert(!std::integral<double>);
}
