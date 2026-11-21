//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.16] std::tuple
//! ============================================================================
/// <tuple> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A fixed-size heterogeneous product whose elements are part of the object, unless an element type
/// is itself a reference or handle. Its layout is an implementation detail.
//! Parameters and outcome
/// Input. Provide a sequence of element types or values from which class template argument
/// deduction can derive them.
/// Outcome. Access by position, by a unique type where supported, or by structured binding.
/// Construction can propagate element exceptions.
/// Language  C++20

//# Standalone source

#include <string_view>
#include <tuple>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.16] std::tuple: A fixed-size heterogeneous product whose elements are part of the
    //# object, unless an element type is itself a reference or handle. Its layout is an
    //# implementation detail.
    const auto config = std::tuple{4, true, std::string_view{"local"}};
    const auto &[threads, enabled, mode] = config;
    return threads == 4 && enabled && mode == "local" ? 0 : 1;
}
