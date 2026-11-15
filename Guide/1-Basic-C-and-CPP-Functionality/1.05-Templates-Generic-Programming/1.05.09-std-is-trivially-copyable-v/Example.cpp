//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.09] std::is_trivially_copyable_v
//! ============================================================================
/// <type_traits> · C++17 variable template for a C++11 trait
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Reports whether T belongs to the trivially copyable category. That property supports certain
/// byte-copy operations under the language's object-representation rules. Padding, endian order and
/// format compatibility remain separate.
//! Parameters and outcome
/// Input. Use a type whose remove_all_extents result is complete or cv void, as required by the
/// trait.
/// Outcome. Produces a compile-time bool. The trait is not a serialization schema or a proof of
/// stable ABI.
/// Language  C++20

//# Standalone source

#include <array>
#include <type_traits>

struct Header {
    unsigned type;
    unsigned length;
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.05.09] std::is_trivially_copyable_v: Reports whether T belongs to the trivially copyable
    //# category. That property supports certain byte-copy operations under the language's
    //# object-representation rules. Padding, endian order and format compatibility remain separate.
    static_assert(std::is_trivially_copyable_v<Header>);
    static_assert(std::is_trivially_copyable_v<std::array<int, 4>>);
}
