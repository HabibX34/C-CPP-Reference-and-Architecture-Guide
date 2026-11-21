//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.15] std::memcpy
//! ============================================================================
/// <cstring> · C byte-copy API in the C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Copies n bytes between nonoverlapping regions. It can copy the object representation of a
/// trivially copyable object. C++20 specifies implicit object creation at the destination in
/// appropriate cases. A byte representation can contain padding and is usually an unsuitable wire
/// format.
//! Parameters and outcome
/// Input. Provide valid readable and writable regions for n bytes. Use memmove when overlap is
/// possible.
/// Outcome. Returns the destination pointer. Overlap or invalid regions violate the contract.
/// Language  C++20

//# Standalone source

#include <array>
#include <cstring>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::array<char, 4> source{'Z', 'Y', '0', '1'};
    std::array<char, 4> header{};
    //# [1.02.15] std::memcpy: Copies n bytes between nonoverlapping regions. It can copy the object
    //# representation of a trivially copyable object. C++20 specifies implicit object creation at the
    //# destination in appropriate cases. A byte representation can contain padding and is usually an
    //# unsuitable wire format.
    std::memcpy(header.data(), source.data(), source.size());
    return header == source ? 0 : 1;
}
