//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.14] Checkpoint
//! ============================================================================
/// Index category: Training Loop and Splits
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// struct Checkpoint;

//! Definition and cost
/// Serializes a versioned finite parameter vector and validates it on read. The example persists
/// weights for an SGD fixture.

//! Parameters, return value and failure states
/// Use a controlled scratch path and expected count. Include optimizer and RNG state for
/// resumable stochastic training.
/// Returns restored weights or reports format, truncation and I/O errors.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_14
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.14-Checkpoint/Example.cpp
