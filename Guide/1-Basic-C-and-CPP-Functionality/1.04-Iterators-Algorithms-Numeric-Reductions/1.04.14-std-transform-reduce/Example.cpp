//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.14] std::transform_reduce
//! ============================================================================
/// <numeric> · C++17 standard library. Selected C++20 non-policy overload.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Applies a unary transformation and reduces its outputs without requiring a caller-side
/// intermediate array. Reduction allows unspecified grouping and ordering.
//! Parameters and outcome
/// Input. Supply the valid range, identity or initial value and compatible operations. Keep
/// callbacks free of sequencing dependencies.
/// Outcome. Returns T. Handle overflow and floating-point reproducibility separately from algorithm
/// choice.
/// Language  C++20

//# Standalone source

#include <array>
#include <functional>
#include <numeric>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::array values{2, 3, 4};
    //# [1.04.14] std::transform_reduce: Applies a unary transformation and reduces its outputs
    //# without requiring a caller-side intermediate array. Reduction allows unspecified grouping and
    //# ordering.
    const auto norm2 = std::transform_reduce(values.begin(), values.end(), 0, std::plus<>{},
                                             [](int n) { return n * n; });
    return norm2 == 29 ? 0 : 1;
}
