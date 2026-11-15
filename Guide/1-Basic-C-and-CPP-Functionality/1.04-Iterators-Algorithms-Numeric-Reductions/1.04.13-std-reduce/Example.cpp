//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.13] std::reduce
//! ============================================================================
/// <numeric> · C++17 standard library. Selected C++20 non-policy overload.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Combines input elements and the initial value with generalized summation. The grouping and
/// operand order can differ from input order. The shown overload uses addition.
//! Parameters and outcome
/// Input. Supply a range and initial value. Use operations and value ranges for which allowed
/// reassociations preserve the required result.
/// Outcome. Returns a T. Floating-point rounding can vary with grouping. The shown overload has no
/// execution-policy argument.
/// Language  C++20

//# Standalone source

#include <array>
#include <numeric>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::array counts{2u, 3u, 5u, 7u};
    //# [1.04.13] std::reduce: Combines input elements and the initial value with generalized
    //# summation. The grouping and operand order can differ from input order. The shown overload uses
    //# addition.
    return std::reduce(counts.begin(), counts.end(), 0u) == 17u ? 0 : 1;
}
