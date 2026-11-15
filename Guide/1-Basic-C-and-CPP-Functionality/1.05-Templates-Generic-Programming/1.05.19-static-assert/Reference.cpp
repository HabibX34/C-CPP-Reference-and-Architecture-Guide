//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.19] static_assert
//! ============================================================================
/// Index category: Compile-Time Evaluation and Contracts
/// Header / Library: C++ core language. Single-argument form since C++17.

//! Signature / Prototype
/// // C++20 forms: static_assert(condition);
/// //               static_assert(condition, "diagnostic");

//! Definition and cost
/// Checks a constant-expression condition during compilation. It is useful for type and target
/// invariants that cannot change after the binary is built.

//! Parameters, return value and failure states
/// Input. Supply a condition meeting the language's constant-expression rules. In C++20, the
/// optional diagnostic is a string literal.
/// Outcome. A false evaluated assertion makes the program ill-formed. A successful assertion
/// generates no runtime branch.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_19
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.19-static-assert/Example.cpp
