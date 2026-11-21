//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.16] atomic_load_explicit
//! ============================================================================
/// Index category: C Language Boundary
/// Header / Library: <stdatomic.h> · C11 generic atomic operation where supported

//! Signature / Prototype
/// C atomic_load_explicit(volatile A* object, memory_order order);
/// /* A denotes an atomic type and C denotes its corresponding non-atomic type. */

//! Definition and cost
/// Reads the value of a C atomic object with explicit ordering. The C11 synopsis above uses
/// volatile A*. Some implementations also accept const-qualified atomic objects. The generic
/// operation can be implemented as a macro or as an external identifier.

//! Parameters, return value and failure states
/// Input. Pass a pointer to an initialized atomic object. Do not use release or acq_rel as the
/// load order.
/// Outcome. Returns the corresponding non-atomic value. It can participate in synchronization
/// when its order and observed value meet the memory-model rules.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_16
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.16-atomic-load-explicit/Example.c
