//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.14] std::span
//! ============================================================================
/// <span> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Borrows contiguous elements. A fixed extent records size in the type and a dynamic extent
/// carries it at runtime. Neither form extends object lifetime or provides general C++20 bounds
/// checks.
//! Parameters and outcome
/// Input. Supply compatible live contiguous storage and respect the extent. span<const T> expresses
/// read-only access through the view.
/// Outcome. data and size describe the elements. size_bytes gives the span's byte size. Index only
/// valid positions.
/// Language  C++20

//# Standalone source

#include <array>
#include <span>

//# [1.03.14] std::span: Borrows contiguous elements. A fixed extent records size in the type and
//# a dynamic extent carries it at runtime. Neither form extends object lifetime or provides
//# general C++20 bounds checks.
int checksum(std::span<const int> items) {
    int sum = 0;
    for (const int value : items)
        sum += value;
    return sum;
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::array samples{2, 3, 5};
    return checksum(samples) == 10 ? 0 : 1;
}
