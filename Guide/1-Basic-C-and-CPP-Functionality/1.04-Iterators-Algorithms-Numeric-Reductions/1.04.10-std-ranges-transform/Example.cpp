//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.10] std::ranges::transform
//! ============================================================================
/// <algorithm> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Applies a unary operation to each projected element and writes one result per input element. It
/// accepts a writable output iterator and does not grow raw buffers by itself.
//! Parameters and outcome
/// Input. Supply sufficient destination space or an appending iterator, plus a compatible operation
/// and optional projection.
/// Outcome. Returns input and output positions after the transformed range. A non-borrowed input
/// range yields a dangling marker for the input position.
/// Language  C++20

//# Standalone source

#include <algorithm>
#include <array>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::array seconds{1, 3, 5};
    std::array<int, 3> milliseconds{};
    const auto result =
        //# [1.04.10] std::ranges::transform: Applies a unary operation to each projected element and
        //# writes one result per input element. It accepts a writable output iterator and does not grow
        //# raw buffers by itself.
        std::ranges::transform(seconds, milliseconds.begin(), [](int s) { return 1000 * s; });
    return result.out == milliseconds.end() && milliseconds[2] == 5000 ? 0 : 1;
}
