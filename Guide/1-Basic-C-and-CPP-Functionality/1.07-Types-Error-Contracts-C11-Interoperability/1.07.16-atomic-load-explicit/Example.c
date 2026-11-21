//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.16] atomic_load_explicit
//! ============================================================================
/// <stdatomic.h> · C11 generic atomic operation where supported
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Reads the value of a C atomic object with explicit ordering. The C11 synopsis above uses
/// volatile A*. Some implementations also accept const-qualified atomic objects. The generic
/// operation can be implemented as a macro or as an external identifier.
//! Parameters and outcome
/// Input. Pass a pointer to an initialized atomic object. Do not use release or acq_rel as the load
/// order.
/// Outcome. Returns the corresponding non-atomic value. It can participate in synchronization when
/// its order and observed value meet the memory-model rules.
/// Language  C11

//# Standalone source

#include <stdatomic.h>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(void) {
    atomic_uint state = 7u;
    //# [1.07.16] atomic_load_explicit: Reads the value of a C atomic object with explicit ordering.
    //# The C11 synopsis above uses volatile A*. Some implementations also accept const-qualified
    //# atomic objects. The generic operation can be implemented as a macro or as an external
    //# identifier.
    const unsigned snapshot = atomic_load_explicit(&state, memory_order_acquire);
    return snapshot == 7u ? 0 : 1;
}
