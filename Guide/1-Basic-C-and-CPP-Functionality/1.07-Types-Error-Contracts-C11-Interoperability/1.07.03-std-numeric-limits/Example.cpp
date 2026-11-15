//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.03] std::numeric_limits
//! ============================================================================
/// <limits> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Exposes numeric type properties to generic code. For floating point, min is the smallest
/// positive normalized value when applicable. lowest is the finite lower bound for standard
/// arithmetic types.
//! Parameters and outcome
/// Input. Select the type whose range you need. Check is_specialized for types outside the standard
/// specializations.
/// Outcome. Returns constants for compile-time or runtime validation. It does not perform a checked
/// conversion.
/// Language  C++20

//# Standalone source

#include <limits>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.07.03] std::numeric_limits: Exposes numeric type properties to generic code. For floating
    //# point, min is the smallest positive normalized value when applicable. lowest is the finite
    //# lower bound for standard arithmetic types.
    using Limits = std::numeric_limits<double>;
    static_assert(Limits::is_specialized);
    return Limits::min() > 0 && Limits::lowest() < 0 ? 0 : 1;
}
