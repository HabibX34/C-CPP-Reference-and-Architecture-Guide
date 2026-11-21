//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.15] std::exclusive_scan
//! ============================================================================
/// <numeric> · C++17 standard library. Selected C++20 non-policy overload.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Writes the reduction of the initial value and the input prefix strictly before each position.
/// The first output equals init. The default operation is addition and grouping can differ from a
/// strict left fold.
//! Parameters and outcome
/// Input. Supply a valid input range and destination for the same number of outputs.
/// Outcome. Returns the past-the-end output iterator. Use an arithmetic type that can represent the
/// prefix totals.
/// Language  C++20

//# Standalone source

#include <array>
#include <numeric>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::array lengths{8, 12, 5};
    std::array<int, 3> offsets{};
    //# [1.04.15] std::exclusive_scan: Writes the reduction of the initial value and the input prefix
    //# strictly before each position. The first output equals init. The default operation is addition
    //# and grouping can differ from a strict left fold.
    std::exclusive_scan(lengths.begin(), lengths.end(), offsets.begin(), 0);
    return offsets == std::array{0, 8, 20} ? 0 : 1;
}
