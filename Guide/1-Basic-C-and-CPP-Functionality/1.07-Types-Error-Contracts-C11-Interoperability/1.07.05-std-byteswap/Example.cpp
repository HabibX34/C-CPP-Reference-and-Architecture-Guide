//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.05] std::byteswap
//! ============================================================================
/// <bit> · C++23 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Returns an integral value with its object representation's bytes reversed. The type must have no
/// padding bits. A compiler may implement this with a target instruction.
//! Parameters and outcome
/// Input. Supply an integral type satisfying the representation requirement. Choose explicitly when
/// swapping is necessary.
/// Outcome. Returns the same integral type by value. A swap is a representation transformation and
/// does not itself detect the target's endianness.
/// Language  C++23

//# Standalone source

#include <bit>
#include <cstdint>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.07.05] std::byteswap: Returns an integral value with its object representation's bytes
    //# reversed. The type must have no padding bits. A compiler may implement this with a target
    //# instruction.
    constexpr auto swapped = std::byteswap(std::uint32_t{0x12345678});
    static_assert(swapped == UINT32_C(0x78563412));
}
