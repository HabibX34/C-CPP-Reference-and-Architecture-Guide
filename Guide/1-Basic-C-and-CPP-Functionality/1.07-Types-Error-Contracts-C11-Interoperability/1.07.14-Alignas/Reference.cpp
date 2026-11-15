//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.14] _Alignas
//! ============================================================================
/// Index category: C Language Boundary
/// Header / Library: C11 core language

//! Signature / Prototype
/// /* Grammar forms: _Alignas(type-name), _Alignas(constant-expression) */

//! Definition and cost
/// Requests a valid alignment for an object declaration. It is a declaration property. It does
/// not change the allocation API's ordinary guarantees for a later heap allocation.

//! Parameters, return value and failure states
/// Input. Use a supported alignment or type. An explicit alignment cannot weaken the alignment
/// the object type already requires.
/// Outcome. Produces an appropriately aligned object or a diagnostic for an invalid declaration.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_14
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.14-Alignas/Example.c
