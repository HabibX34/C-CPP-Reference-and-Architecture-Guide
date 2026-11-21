//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.09] assert
//! ============================================================================
/// Index category: Errors and Diagnostics
/// Header / Library: <cassert> · C/C++ diagnostic macro

//! Signature / Prototype
/// // C++20 function-like macro form: assert(condition)

//! Definition and cost
/// When enabled, checks a runtime expression. A failed assertion emits a diagnostic and aborts.
/// Defining NDEBUG before including the header disables evaluation of the assertion.

//! Parameters, return value and failure states
/// Input. Pass an internal invariant without required side effects. Parenthesize an expression
/// with commas as needed for the macro.
/// Outcome. A true assertion continues. A disabled assertion has no runtime check, so normal
/// error handling must remain independent.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_09
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.09-assert/Example.cpp
