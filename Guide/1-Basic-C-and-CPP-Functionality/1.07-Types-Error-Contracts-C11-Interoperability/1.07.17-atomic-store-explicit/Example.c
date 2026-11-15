//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.17] atomic_store_explicit
//! ============================================================================
/// <stdatomic.h> · C11 generic atomic operation where supported
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Atomically replaces the stored value with the desired value. The order determines whether the
/// store can publish preceding effects to an observing operation.
//! Parameters and outcome
/// Input. Pass the initialized atomic object, desired value and valid store order. Do not use
/// consume, acquire or acq_rel for a store.
/// Outcome. Returns void. The atomic object's modification order includes the store.
/// Language  C11

//# Standalone source

#include <stdatomic.h>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(void) {
    atomic_uint ready = 0u;
    //# [1.07.17] atomic_store_explicit: Atomically replaces the stored value with the desired value.
    //# The order determines whether the store can publish preceding effects to an observing
    //# operation.
    atomic_store_explicit(&ready, 1u, memory_order_release);
    return atomic_load_explicit(&ready, memory_order_acquire) == 1u ? 0 : 1;
}
