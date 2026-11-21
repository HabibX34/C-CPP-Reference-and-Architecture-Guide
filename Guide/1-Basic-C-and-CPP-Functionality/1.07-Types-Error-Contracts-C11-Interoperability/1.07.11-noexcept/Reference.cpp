//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.11] noexcept
//! ============================================================================
/// Index category: Errors and Diagnostics
/// Header / Library: C++ core language

//! Signature / Prototype
/// int rollback(int& pending) noexcept;
/// // Expression form: noexcept(expression)

//! Definition and cost
/// A nonthrowing exception specification changes the function contract. An exception that escapes
/// a nonthrowing function leads to termination. The noexcept expression examines its operand
/// without evaluating it.

//! Parameters, return value and failure states
/// Input. Declare a function nonthrowing only when its failure policy and called operations
/// support that contract.
/// Outcome. The expression form is a compile-time bool. The specification does not catch
/// exceptions or convert them to status codes.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_11
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.11-noexcept/Example.cpp
