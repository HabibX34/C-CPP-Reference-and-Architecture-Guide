//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.03.01] LinearRegression
//! ============================================================================
/// Index category: Regression and Classification
/// Header / Library: main.cpp and tape.hpp · guide C++20 model definitions

//! Signature / Prototype
/// struct LinearRegression;

//! Definition and cost
/// Predicts a continuous value with a scalar affine model and trains by squared error.

//! Parameters, return value and failure states
/// Provide paired numeric inputs and targets and a stable learning rate. Scale features when
/// magnitudes differ.
/// Returns predictions. A trained fixture should reduce held-out squared error.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_03_01
//# Complete program: Guide/6-AI-Models-from-Scratch/6.03-Linear-Models-and-Deep-Networks/6.03.01-LinearRegression/Example.cpp
