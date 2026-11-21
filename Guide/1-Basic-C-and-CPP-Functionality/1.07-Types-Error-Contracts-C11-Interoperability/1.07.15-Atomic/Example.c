//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.15] _Atomic
//! ============================================================================
/// C11 core language. Operations in <stdatomic.h> where provided.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Declares an atomic type or atomic qualification. C atomic operations use the C memory model.
/// Support and lock-free behavior depend on the implementation and type. Do not assume ABI
/// interchangeability with std::atomic.
//! Parameters and outcome
/// Input. Select a supported type and initialize the object before publishing it to concurrent
/// users.
/// Outcome. Operations on a correctly used atomic object are indivisible as specified. Use
/// appropriate ordering for communication with other data.
/// Language  C11

//# Standalone source

#include <stdatomic.h>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(void) {
    //# [1.07.15] _Atomic: Declares an atomic type or atomic qualification. C atomic operations use
    //# the C memory model. Support and lock-free behavior depend on the implementation and type. Do
    //# not assume ABI interchangeability with std::atomic.
    _Atomic(unsigned) sequence = 0;
    atomic_store_explicit(&sequence, 3u, memory_order_relaxed);
    return atomic_load_explicit(&sequence, memory_order_relaxed) == 3u ? 0 : 1;
}
