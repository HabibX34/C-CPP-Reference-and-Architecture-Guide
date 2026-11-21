//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.15] _Atomic
//! ============================================================================
/// Index category: C Language Boundary
/// Header / Library: C11 core language. Operations in <stdatomic.h> where provided.

//! Signature / Prototype
/// /* Forms: _Atomic(type-name) and the _Atomic type qualifier. */

//! Definition and cost
/// Declares an atomic type or atomic qualification. C atomic operations use the C memory model.
/// Support and lock-free behavior depend on the implementation and type. Do not assume ABI
/// interchangeability with std::atomic.

//! Parameters, return value and failure states
/// Input. Select a supported type and initialize the object before publishing it to concurrent
/// users.
/// Outcome. Operations on a correctly used atomic object are indivisible as specified. Use
/// appropriate ordering for communication with other data.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_15
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.15-Atomic/Example.c
