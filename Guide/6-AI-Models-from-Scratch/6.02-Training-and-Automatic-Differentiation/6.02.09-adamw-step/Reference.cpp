//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.09] adamw_step
//! ============================================================================
/// Index category: Optimization
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// void adamw_step(std::span<double> weights, std::span<const double> grad, AdamState& state, double lr, double decay);

//! Definition and cost
/// Applies bias-corrected moment estimates and decoupled weight decay. Step number participates
/// in bias correction.

//! Parameters, return value and failure states
/// Provide persistent first and second moments, positive learning rate and nonnegative decay.
/// Decide which parameters receive decay.
/// Updates weights and state. Checkpoint both for a faithful resume.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_09
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.09-adamw-step/Example.cpp
