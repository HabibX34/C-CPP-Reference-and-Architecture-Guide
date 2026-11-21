//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.02] Tape
//! ============================================================================
/// Index category: Reverse Mode Tape
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// class Tape;

//! Definition and cost
/// Stores scalar primal values, local derivative edges and accumulated adjoints in creation
/// order.

//! Parameters, return value and failure states
/// Create leaves and apply differentiable operators. Keep the tape alive until all variables and
/// gradient consumers finish.
/// Returns a node handle. Nonfinite values and inconsistent ownership are rejected.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_02
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.02-Tape/Example.cpp
