//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.18] if constexpr
//! ============================================================================
/// C++17 core language
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Selects a branch using a compile-time condition. In a templated entity, a discarded branch is
/// not instantiated when the condition is no longer value-dependent after instantiation. Ordinary
/// syntax and applicable non-dependent checks still apply.
//! Parameters and outcome
/// Input. Use a condition satisfying the constant-expression requirements.
/// Outcome. The selected branch supplies behavior. A discarded return statement does not
/// participate in return type deduction.
/// Language  C++20

//# Standalone source

#include <type_traits>

template <class T> constexpr auto payload(const T &value) {
    //# [1.05.18] if constexpr: Selects a branch using a compile-time condition. In a templated
    //# entity, a discarded branch is not instantiated when the condition is no longer value-dependent
    //# after instantiation. Ordinary syntax and applicable non-dependent checks still apply.
    if constexpr (std::is_pointer_v<T>)
        return *value;
    else
        return value;
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr int value = 9;
    static_assert(payload(value) == payload(&value));
}
