//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.14] std::align
//! ============================================================================
/// <memory> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Finds the first aligned address at which size bytes fit in the supplied range. On success, it
/// subtracts the leading padding from space. A caller implementing an arena separately consumes the
/// payload size.
//! Parameters and outcome
/// Input. Use a power-of-two alignment, required size, starting pointer and available byte count.
/// Outcome. Returns the aligned pointer or null. On failure it leaves ptr and space unchanged.
/// Language  C++20

//# Standalone source

#include <cstddef>
#include <memory>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    alignas(16) std::byte buffer[48];
    void *cursor = buffer + 1;
    std::size_t space = sizeof buffer - 1;
    //# [1.02.14] std::align: Finds the first aligned address at which size bytes fit in the supplied
    //# range. On success, it subtracts the leading padding from space. A caller implementing an arena
    //# separately consumes the payload size.
    const auto *slot = std::align(16, 8, cursor, space);
    return slot == buffer + 16 && space == 32 ? 0 : 1;
}
