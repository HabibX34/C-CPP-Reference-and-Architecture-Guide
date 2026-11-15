//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.13] evaluate
//! ============================================================================
/// Index category: Training Loop and Splits
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// double evaluate(std::span<const double> w, std::span<const Point> rows);

//! Definition and cost
/// Computes mean squared prediction error without mutating weights.

//! Parameters, return value and failure states
/// Use held-out rows and the same input units as training. Keep preprocessing parameters frozen.
/// Returns a scalar metric. An empty evaluation set is invalid.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_13
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.13-evaluate/Example.cpp
