//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.19] static_assert
//! ============================================================================
/// C++ core language. Single-argument form since C++17.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Checks a constant-expression condition during compilation. It is useful for type and target
/// invariants that cannot change after the binary is built.
//! Parameters and outcome
/// Input. Supply a condition meeting the language's constant-expression rules. In C++20, the
/// optional diagnostic is a string literal.
/// Outcome. A false evaluated assertion makes the program ill-formed. A successful assertion
/// generates no runtime branch.
/// Language  C++20

//# Standalone source

#include <climits>
#include <cstdint>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.05.19] static_assert: Checks a constant-expression condition during compilation. It is
    //# useful for type and target invariants that cannot change after the binary is built.
    static_assert(CHAR_BIT == 8, "The wire format uses octets");
    static_assert(sizeof(std::uint32_t) == 4);
}
