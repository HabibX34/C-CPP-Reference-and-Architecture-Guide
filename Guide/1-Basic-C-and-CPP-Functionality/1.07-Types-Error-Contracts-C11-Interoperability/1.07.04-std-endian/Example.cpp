//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.04] std::endian
//! ============================================================================
/// <bit> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Describes the byte order of scalar types on the target. On a mixed-endian implementation, native
/// can compare unequal to both little and big.
//! Parameters and outcome
/// Input. Compare native with little or big when choosing a representation path.
/// Outcome. Provides compile-time constants. Explicit shifts and masks can encode a wire order
/// regardless of native byte order.
/// Language  C++20

//# Standalone source

#include <array>
#include <bit>
#include <cstdint>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr auto number = std::uint32_t{0x01020304};
    const auto raw = std::bit_cast<std::array<unsigned char, 4>>(number);
    //# [1.07.04] std::endian: Describes the byte order of scalar types on the target. On a
    //# mixed-endian implementation, native can compare unequal to both little and big.
    if constexpr (std::endian::native == std::endian::little)
        return raw[0] == 4 ? 0 : 1;
    if constexpr (std::endian::native == std::endian::big)
        return raw[0] == 1 ? 0 : 1;
    return 0; // A wire encoder would use explicit shifts on a mixed target.
}
