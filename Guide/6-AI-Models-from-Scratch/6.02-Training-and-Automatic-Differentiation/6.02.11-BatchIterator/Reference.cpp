//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.11] BatchIterator
//! ============================================================================
/// Index category: Training Loop and Splits
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// struct BatchIterator;

//! Definition and cost
/// Builds a seeded order over training-example indices and yields bounded batches.

//! Parameters, return value and failure states
/// Use a seed derived from the run and epoch. Fit preprocessing only on training data.
/// Produces index spans borrowing the owned permutation. The final batch may be short.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_11
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.11-BatchIterator/Example.cpp
