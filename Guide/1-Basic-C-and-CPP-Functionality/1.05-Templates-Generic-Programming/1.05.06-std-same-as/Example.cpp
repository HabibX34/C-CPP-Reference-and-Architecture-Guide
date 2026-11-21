//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.06] std::same_as
//! ============================================================================
/// <concepts> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A concept satisfied only when its types are identical. Its symmetric definition also matters to
/// constraint subsumption during overload ordering.
//! Parameters and outcome
/// Input. Supply the two types, preserving references and cv qualifiers when those distinctions are
/// part of the contract.
/// Outcome. Satisfied for identical types. int and const int are distinct.
/// Language  C++20

//# Standalone source

#include <concepts>

template <class T>
//# [1.05.06] std::same_as: A concept satisfied only when its types are identical. Its symmetric
//# definition also matters to constraint subsumption during overload ordering.
concept Index = std::same_as<T, unsigned>;

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    static_assert(Index<unsigned>);
    static_assert(!Index<const unsigned>);
}
