//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.16] consteval
//! ============================================================================
/// C++20 core language
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Declares an immediate function. A potentially evaluated immediate invocation outside an
/// immediate function context must produce a constant expression, subject to the language's
/// immediate-context rules.
//! Parameters and outcome
/// Input. Provide arguments and operations valid in the required constant-evaluation context.
/// Outcome. Returns a compile-time value in ordinary external calls. Invalid immediate invocations
/// are ill-formed.
/// Language  C++20

//# Standalone source

//# [1.05.16] consteval: Declares an immediate function. A potentially evaluated immediate
//# invocation outside an immediate function context must produce a constant expression, subject
//# to the language's immediate-context rules.
consteval unsigned opcode(unsigned group, unsigned offset) {
    return (group << 8) | offset;
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr auto code = opcode(0x12, 0x34);
    static_assert(code == 0x1234);
}
