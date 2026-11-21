//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.08] std::remove_cvref_t
//! ============================================================================
/// <type_traits> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Removes a reference, then top-level const and volatile qualification. It preserves array and
/// function types instead of applying by-value decay.
//! Parameters and outcome
/// Input. Pass any type T.
/// Outcome. Produces a type alias at compile time and performs no runtime operation.
/// Language  C++20

//# Standalone source

#include <concepts>
#include <type_traits>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    using Ref = const volatile int &;
    //# [1.05.08] std::remove_cvref_t: Removes a reference, then top-level const and volatile
    //# qualification. It preserves array and function types instead of applying by-value decay.
    static_assert(std::same_as<std::remove_cvref_t<Ref>, int>);
    static_assert(std::same_as<std::remove_cvref_t<const int (&)[3]>, int[3]>);
}
