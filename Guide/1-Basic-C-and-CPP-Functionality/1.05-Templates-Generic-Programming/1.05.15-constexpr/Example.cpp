//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.15] constexpr
//! ============================================================================
/// C++ core language
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Makes a function eligible for constant evaluation when an invocation meets the rules. A
/// constexpr object has constant initialization requirements and is const. A constexpr function may
/// also execute at runtime.
//! Parameters and outcome
/// Input. Supply constant-expression arguments and operations when the caller needs a constant
/// expression.
/// Outcome. The same function can return a compile-time constant or a runtime value.
/// Language  C++20

//# Standalone source

//# [1.05.15] constexpr: Makes a function eligible for constant evaluation when an invocation
//# meets the rules. A constexpr object has constant initialization requirements and is const. A
//# constexpr function may also execute at runtime.
constexpr int clamp_nonnegative(int value) noexcept {
    return value < 0 ? 0 : value;
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **) {
    static_assert(clamp_nonnegative(-7) == 0);
    return clamp_nonnegative(argc) == argc ? 0 : 1;
}
