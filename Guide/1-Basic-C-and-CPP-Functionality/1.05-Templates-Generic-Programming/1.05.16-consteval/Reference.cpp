//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.16] consteval
//! ============================================================================
/// Index category: Compile-Time Evaluation and Contracts
/// Header / Library: C++20 core language

//! Signature / Prototype
/// consteval unsigned opcode(unsigned group, unsigned offset);

//! Definition and cost
/// Declares an immediate function. A potentially evaluated immediate invocation outside an
/// immediate function context must produce a constant expression, subject to the language's
/// immediate-context rules.

//! Parameters, return value and failure states
/// Input. Provide arguments and operations valid in the required constant-evaluation context.
/// Outcome. Returns a compile-time value in ordinary external calls. Invalid immediate
/// invocations are ill-formed.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_16
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.16-consteval/Example.cpp
