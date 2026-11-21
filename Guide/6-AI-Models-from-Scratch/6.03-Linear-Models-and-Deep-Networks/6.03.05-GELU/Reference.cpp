//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.03.05] GELU
//! ============================================================================
/// Index category: Dense Layers and Activations
/// Header / Library: main.cpp and tape.hpp · guide C++20 model definitions

//! Signature / Prototype
/// Variable GELU(Variable x);

//! Definition and cost
/// Applies a smooth Gaussian error linear unit using the standard tanh approximation.

//! Parameters, return value and failure states
/// Pass a finite live scalar. The same forward approximation defines the derivative path.
/// Returns a differentiable tape variable.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_03_05
//# Complete program: Guide/6-AI-Models-from-Scratch/6.03-Linear-Models-and-Deep-Networks/6.03.05-GELU/Example.cpp
