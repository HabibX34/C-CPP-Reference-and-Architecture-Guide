//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.07] sgd_step
//! ============================================================================
/// Index category: Optimization
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// void sgd_step(std::span<double> weights, std::span<const double> grad, double lr);

//! Definition and cost
/// Applies parameter -= learning_rate × gradient.

//! Parameters, return value and failure states
/// Pass compatible ranges and a positive learning rate. Clear or recompute gradients at each
/// intended step.
/// Mutates weights. Invalid shapes or nonfinite gradients are rejected before updates.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_07
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.07-sgd-step/Example.cpp
