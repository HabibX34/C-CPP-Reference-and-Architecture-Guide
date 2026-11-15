//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.02] std::uint32_t
//! ============================================================================
/// <cstdint> · C++11 standard library. Available where the exact-width type exists.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Represents a fixed-width unsigned value when the implementation provides that type. The width
/// can express a protocol field or bit mask. Its in-memory byte order still depends on the target.
//! Parameters and outcome
/// Input. Validate external numeric values before narrowing. Use explicit shifts and masks for wire
/// encoding.
/// Outcome. The type can store values from zero through 2^32 minus one. The usual arithmetic
/// conversions still apply to expressions.
/// Language  C++20

//# Standalone source

#include <array>
#include <cstdint>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.07.02] std::uint32_t: Represents a fixed-width unsigned value when the implementation
    //# provides that type. The width can express a protocol field or bit mask. Its in-memory byte
    //# order still depends on the target.
    constexpr std::array<std::uint32_t, 4> wire{0x12, 0x34, 0x56, 0x78};
    const std::uint32_t value = (wire[0] << 24) | (wire[1] << 16) | (wire[2] << 8) | wire[3];
    return value == UINT32_C(0x12345678) ? 0 : 1;
}
