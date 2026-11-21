//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.03] backward
//! ============================================================================
/// Index category: Reverse Mode Tape
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// void Tape::backward(Variable output);

//! Definition and cost
/// Seeds the output adjoint with one and traverses nodes in reverse topological order,
/// accumulating chain-rule contributions.

//! Parameters, return value and failure states
/// Pass a scalar output belonging to the tape. Read trainable leaf gradients after the pass.
/// Returns void. A new pass resets adjoints before propagation.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_03
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.03-backward/Example.cpp
