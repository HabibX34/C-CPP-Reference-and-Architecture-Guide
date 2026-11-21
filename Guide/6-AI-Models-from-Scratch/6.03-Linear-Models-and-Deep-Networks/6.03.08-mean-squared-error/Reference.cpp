//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.03.08] mean_squared_error
//! ============================================================================
/// Index category: Diagnostics and Metrics
/// Header / Library: main.cpp and tape.hpp · guide C++20 model definitions

//! Signature / Prototype
/// double mean_squared_error(std::span<const double> prediction, std::span<const double> target);

//! Definition and cost
/// Averages squared residuals in the regression target's units squared.

//! Parameters, return value and failure states
/// Pass equal-size nonempty arrays with consistent units.
/// Returns the mean squared error or throws for shape mismatch.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_03_08
//# Complete program: Guide/6-AI-Models-from-Scratch/6.03-Linear-Models-and-Deep-Networks/6.03.08-mean-squared-error/Example.cpp
