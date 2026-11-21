//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.06] gradient_check
//! ============================================================================
/// Index category: Gradient Validation
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// bool gradient_check(std::span<const double> analytic, std::span<const double> numerical, double tolerance);

//! Definition and cost
/// Compares gradients using an absolute-plus-relative tolerance. It detects local derivative and
/// indexing errors.

//! Parameters, return value and failure states
/// Supply equal-length finite vectors and a positive tolerance.
/// Returns true only when all components agree within the tolerance.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_06
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.06-gradient-check/Example.cpp
