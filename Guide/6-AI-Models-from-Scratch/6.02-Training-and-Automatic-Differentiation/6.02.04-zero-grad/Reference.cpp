//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.04] zero_grad
//! ============================================================================
/// Index category: Reverse Mode Tape
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// void Tape::zero_grad() noexcept;

//! Definition and cost
/// Resets accumulated adjoints without changing primals or graph edges.

//! Parameters, return value and failure states
/// Call before an independent accumulation phase, or rely on backward's reset in this lab.
/// Returns void. Variable references remain valid.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_04
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.04-zero-grad/Example.cpp
