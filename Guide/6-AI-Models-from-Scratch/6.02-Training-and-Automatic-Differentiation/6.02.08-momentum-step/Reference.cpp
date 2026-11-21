//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.08] momentum_step
//! ============================================================================
/// Index category: Optimization
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// void momentum_step(std::span<double> weights, std::span<double> velocity, std::span<const double> grad, double lr, double beta);

//! Definition and cost
/// Accumulates an exponential velocity and steps weights with it. This example uses velocity =
/// beta*velocity + gradient.

//! Parameters, return value and failure states
/// Supply persistent velocity initialized to zero, beta in [0,1) and matching parameters.
/// Mutates velocity and weights. State length must stay compatible across steps.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_08
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.08-momentum-step/Example.cpp
