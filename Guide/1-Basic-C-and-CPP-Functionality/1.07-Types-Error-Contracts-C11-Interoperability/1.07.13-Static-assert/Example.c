//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.13] _Static_assert
//! ============================================================================
/// C11 core language
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Checks an integer constant expression during C translation. It can validate an external-format
/// or ABI assumption before the program is linked.
//! Parameters and outcome
/// Input. Pass a C integer constant expression and a string-literal diagnostic.
/// Outcome. A false expression requires a diagnostic. A true assertion generates no runtime work.
/// Language  C11

//# Standalone source

#include <limits.h>
#include <stdint.h>

//# [1.07.13] _Static_assert: Checks an integer constant expression during C translation. It can
//# validate an external-format or ABI assumption before the program is linked.
_Static_assert(CHAR_BIT == 8, "protocol fields are octets");
_Static_assert(sizeof(uint32_t) == 4, "protocol uses four-octet words");

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(void) {
    return 0;
}
