//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.12] std::accumulate
//! ============================================================================
/// <numeric> · C++ standard library. constexpr in C++20.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Performs a left fold in input order. Since C++20, each step moves the accumulator into the
/// binary operation or plus expression. The initial value establishes the accumulator and result
/// type.
//! Parameters and outcome
/// Input. Pass a valid range, intentional initial type and optional operation.
/// Outcome. Returns the final T. Use a wide enough type and an operation whose arithmetic can
/// handle the entire range.
/// Language  C++20

//# Standalone source

#include <array>
#include <cstdint>
#include <numeric>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::array<std::int64_t, 2> bytes{2'000'000'000, 2'000'000'000};
    //# [1.04.12] std::accumulate: Performs a left fold in input order. Since C++20, each step moves
    //# the accumulator into the binary operation or plus expression. The initial value establishes
    //# the accumulator and result type.
    const auto total = std::accumulate(bytes.begin(), bytes.end(), std::int64_t{0});
    return total == 4'000'000'000LL ? 0 : 1;
}
