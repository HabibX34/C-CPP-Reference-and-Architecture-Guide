//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.10] clip_grad_norm
//! ============================================================================
/// Index category: Optimization
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// double clip_grad_norm(std::span<double> gradients, double limit);

//! Definition and cost
/// Computes a stable L2 norm and rescales the whole vector only if it exceeds the cap.

//! Parameters, return value and failure states
/// Supply finite gradients and a positive cap. Clip before the optimizer update.
/// Returns the original norm and mutates gradients if required.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_10
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.10-clip-grad-norm/Example.cpp
