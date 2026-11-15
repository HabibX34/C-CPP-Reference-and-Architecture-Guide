//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.13] _Static_assert
//! ============================================================================
/// Index category: C Language Boundary
/// Header / Library: C11 core language

//! Signature / Prototype
/// /* Grammar form: _Static_assert(integer_constant_expression, "diagnostic"); */

//! Definition and cost
/// Checks an integer constant expression during C translation. It can validate an external-format
/// or ABI assumption before the program is linked.

//! Parameters, return value and failure states
/// Input. Pass a C integer constant expression and a string-literal diagnostic.
/// Outcome. A false expression requires a diagnostic. A true assertion generates no runtime work.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_13
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.13-Static-assert/Example.c
