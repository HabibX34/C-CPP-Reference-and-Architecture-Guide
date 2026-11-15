//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.17] atomic_store_explicit
//! ============================================================================
/// Index category: C Language Boundary
/// Header / Library: <stdatomic.h> · C11 generic atomic operation where supported

//! Signature / Prototype
/// void atomic_store_explicit(volatile A* object, C desired, memory_order order);
/// /* A denotes an atomic type and C denotes its corresponding non-atomic type. */

//! Definition and cost
/// Atomically replaces the stored value with the desired value. The order determines whether the
/// store can publish preceding effects to an observing operation.

//! Parameters, return value and failure states
/// Input. Pass the initialized atomic object, desired value and valid store order. Do not use
/// consume, acquire or acq_rel for a store.
/// Outcome. Returns void. The atomic object's modification order includes the store.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_17
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.17-atomic-store-explicit/Example.c
