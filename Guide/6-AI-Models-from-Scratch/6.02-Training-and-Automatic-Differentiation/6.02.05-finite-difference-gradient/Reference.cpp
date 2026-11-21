//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.05] finite_difference_gradient
//! ============================================================================
/// Index category: Gradient Validation
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// std::vector<double> finite_difference_gradient(const Objective& fn, std::vector<double> x, double h);

//! Definition and cost
/// Approximates derivatives by centered perturbations of each parameter. It requires two forward
/// evaluations per scalar parameter.

//! Parameters, return value and failure states
/// Use a deterministic differentiable fixture and positive step size. Keep noise and
/// discontinuities out of the test.
/// Returns the approximate gradient. Choose a step and tolerance appropriate to numerical
/// conditioning.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_05
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.05-finite-difference-gradient/Example.cpp
