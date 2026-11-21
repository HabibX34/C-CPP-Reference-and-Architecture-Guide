//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.18] if constexpr
//! ============================================================================
/// Index category: Compile-Time Evaluation and Contracts
/// Header / Library: C++17 core language

//! Signature / Prototype
/// // Language form: if constexpr (constant_condition) statement

//! Definition and cost
/// Selects a branch using a compile-time condition. In a templated entity, a discarded branch is
/// not instantiated when the condition is no longer value-dependent after instantiation. Ordinary
/// syntax and applicable non-dependent checks still apply.

//! Parameters, return value and failure states
/// Input. Use a condition satisfying the constant-expression requirements.
/// Outcome. The selected branch supplies behavior. A discarded return statement does not
/// participate in return type deduction.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_18
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.18-if-constexpr/Example.cpp
