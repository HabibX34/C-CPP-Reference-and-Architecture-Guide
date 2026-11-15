//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.17] std::memset
//! ============================================================================
/// <cstring> · C byte-fill API in the C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Fills a region with n copies of c converted to unsigned char. It operates on representations and
/// does not perform C++ assignment or arbitrary object initialization. Dead-store elimination can
/// remove an ordinary wipe.
//! Parameters and outcome
/// Input. Supply a writable byte range and the intended byte value.
/// Outcome. Returns the destination. Filling a live nontrivial object or using this call for
/// guaranteed secret erasure requires a different contract.
/// Language  C++20

//# Standalone source

#include <array>
#include <cstring>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::array<unsigned char, 16> padding{};
    //# [1.02.17] std::memset: Fills a region with n copies of c converted to unsigned char. It
    //# operates on representations and does not perform C++ assignment or arbitrary object
    //# initialization. Dead-store elimination can remove an ordinary wipe.
    std::memset(padding.data(), 0xff, padding.size());
    for (auto byte : padding)
        if (byte != 255)
            return 1;
    return 0;
}
