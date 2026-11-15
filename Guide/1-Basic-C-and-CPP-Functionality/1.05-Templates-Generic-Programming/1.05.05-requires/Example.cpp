//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.05] requires
//! ============================================================================
/// C++20 core language
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A requires-expression checks whether stated requirements are valid. A requires-clause constrains
/// a declaration. Within a templated context, an invalid dependent requirement normally makes the
/// requirement false.
//! Parameters and outcome
/// Input. Use a requirement expression and choose whether to check syntax, a type, a noexcept
/// property or a nested constraint.
/// Outcome. A requires-expression yields a constant bool. A constrained candidate participates only
/// when its constraint is satisfied.
/// Language  C++20

//# Standalone source

#include <array>

template <class T>
//# [1.05.05] requires: A requires-expression checks whether stated requirements are valid. A
//# requires-clause constrains a declaration. Within a templated context, an invalid dependent
//# requirement normally makes the requirement false.
concept HasSize = requires(const T &x) { x.size(); };

template <HasSize T> constexpr auto count(const T &value) {
    return value.size();
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::array<int, 3> data{};
    static_assert(!HasSize<int>);
    return count(data) == 3 ? 0 : 1;
}
