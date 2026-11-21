//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.01] std::size_t
//! ============================================================================
/// <cstddef> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Can represent the size in bytes of any object the implementation supports. It is the type of
/// sizeof. Unsigned wraparound is defined but can turn an oversized allocation request into a much
/// smaller one.
//! Parameters and outcome
/// Input. Use it for object sizes and buffer extents. Validate conversions from signed counts and
/// external fields.
/// Outcome. Check multiplication and addition before allocating or forming a pointer.
/// Language  C++20

//# Standalone source

#include <cstddef>
#include <limits>
#include <optional>

//# [1.07.01] std::size_t: Can represent the size in bytes of any object the implementation
//# supports. It is the type of sizeof. Unsigned wraparound is defined but can turn an oversized
//# allocation request into a much smaller one.
std::optional<std::size_t> bytes_for(std::size_t n, std::size_t width) {
    if (width != 0 && n > std::numeric_limits<std::size_t>::max() / width)
        return std::nullopt;
    return n * width;
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const auto large = std::numeric_limits<std::size_t>::max();
    return bytes_for(4, 8) == 32 && !bytes_for(large, 2) ? 0 : 1;
}
