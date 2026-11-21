//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.01] Variable
//! ============================================================================
/// Index category: Reverse Mode Tape
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// struct Variable;

//! Definition and cost
/// A scalar reference into one tape generation. It carries a node ID and an owning-tape pointer
/// without owning storage.

//! Parameters, return value and failure states
/// Use variables from the same live tape in an expression. Build a fresh tape for another
/// independent batch.
/// Exposes primal and gradient values. Invalid IDs and cross-tape operands raise errors.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_01
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.01-Variable/Example.cpp
