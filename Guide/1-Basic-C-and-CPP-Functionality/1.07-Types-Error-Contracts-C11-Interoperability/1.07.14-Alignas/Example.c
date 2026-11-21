//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.14] _Alignas
//! ============================================================================
/// C11 core language
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Requests a valid alignment for an object declaration. It is a declaration property. It does not
/// change the allocation API's ordinary guarantees for a later heap allocation.
//! Parameters and outcome
/// Input. Use a supported alignment or type. An explicit alignment cannot weaken the alignment the
/// object type already requires.
/// Outcome. Produces an appropriately aligned object or a diagnostic for an invalid declaration.
/// Language  C11

//# Standalone source

#include <stddef.h>

//# [1.07.14] _Alignas: Requests a valid alignment for an object declaration. It is a declaration
//# property. It does not change the allocation API's ordinary guarantees for a later heap
//# allocation.
_Alignas(max_align_t) static unsigned char scratch[64];

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(void) {
    scratch[0] = 42;
    return scratch[0] == 42 ? 0 : 1;
}
