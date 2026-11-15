//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.18] std::bit_cast
//! ============================================================================
/// <bit> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Produces a new value from the source object's representation. The two types must have equal size
/// and be trivially copyable. The source bits must satisfy the destination's representation and
/// lifetime rules. Byte order remains native.
//! Parameters and outcome
/// Input. Supply the source and an explicit destination type. Check assumptions about padding,
/// endian order and representation validity at format boundaries.
/// Outcome. Returns by value with no reference alias. Constant evaluation is available when
/// additional type restrictions are met.
/// Language  C++20

//# Standalone source

#include <array>
#include <bit>
#include <cstdint>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    using Bytes = std::array<unsigned char, sizeof(std::uint32_t)>;
    constexpr std::uint32_t word = 0x12345678;
    //# [1.02.18] std::bit_cast: Produces a new value from the source object's representation. The two
    //# types must have equal size and be trivially copyable. The source bits must satisfy the
    //# destination's representation and lifetime rules. Byte order remains native.
    const auto bytes = std::bit_cast<Bytes>(word);
    return std::bit_cast<std::uint32_t>(bytes) == word ? 0 : 1;
}
