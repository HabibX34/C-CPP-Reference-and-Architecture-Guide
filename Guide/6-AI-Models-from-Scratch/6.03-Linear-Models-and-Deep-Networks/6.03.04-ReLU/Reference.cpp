//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.03.04] ReLU
//! ============================================================================
/// Index category: Dense Layers and Activations
/// Header / Library: main.cpp and tape.hpp · guide C++20 model definitions

//! Signature / Prototype
/// Variable ReLU(Variable x);

//! Definition and cost
/// Returns x for positive input and zero otherwise. The example selects zero derivative at the
/// boundary.

//! Parameters, return value and failure states
/// Pass a live tape variable. Gradient checks should avoid the kink.
/// Returns a tape variable. Inactive units contribute zero gradient.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_03_04
//# Complete program: Guide/6-AI-Models-from-Scratch/6.03-Linear-Models-and-Deep-Networks/6.03.04-ReLU/Example.cpp
