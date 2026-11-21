//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.15] constexpr
//! ============================================================================
/// Index category: Compile-Time Evaluation and Contracts
/// Header / Library: C++ core language

//! Signature / Prototype
/// constexpr int clamp_nonnegative(int value) noexcept;

//! Definition and cost
/// Makes a function eligible for constant evaluation when an invocation meets the rules. A
/// constexpr object has constant initialization requirements and is const. A constexpr function
/// may also execute at runtime.

//! Parameters, return value and failure states
/// Input. Supply constant-expression arguments and operations when the caller needs a constant
/// expression.
/// Outcome. The same function can return a compile-time constant or a runtime value.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_15
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.15-constexpr/Example.cpp
