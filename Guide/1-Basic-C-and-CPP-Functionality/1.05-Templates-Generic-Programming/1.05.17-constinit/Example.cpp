//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.17] constinit
//! ============================================================================
/// C++20 core language
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Requires a variable with static or thread storage duration to be statically initialized. This
/// can prevent an accidental dependency on dynamic initialization order. It does not make the
/// variable const.
//! Parameters and outcome
/// Input. Apply it to a suitable variable with an initializer that avoids dynamic initialization.
/// Outcome. The variable retains its ordinary type and can remain mutable. An initializer that
/// requires dynamic initialization makes the declaration ill-formed.
/// Language  C++20

//# Standalone source

//# [1.05.17] constinit: Requires a variable with static or thread storage duration to be
//# statically initialized. This can prevent an accidental dependency on dynamic initialization
//# order. It does not make the variable const.
constinit int state = 1;

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    ++state;
    return state == 2 ? 0 : 1;
}
