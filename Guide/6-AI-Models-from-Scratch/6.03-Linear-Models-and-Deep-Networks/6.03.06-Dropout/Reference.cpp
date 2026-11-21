//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.03.06] Dropout
//! ============================================================================
/// Index category: Dense Layers and Activations
/// Header / Library: main.cpp and tape.hpp · guide C++20 model definitions

//! Signature / Prototype
/// struct Dropout;

//! Definition and cost
/// Applies an inverted Bernoulli mask during training and leaves inference values unchanged.

//! Parameters, return value and failure states
/// Provide probability in [0,1), a seeded generator and an explicit training flag.
/// Returns a tape variable. Training survivors scale by 1/(1-p).

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_03_06
//# Complete program: Guide/6-AI-Models-from-Scratch/6.03-Linear-Models-and-Deep-Networks/6.03.06-Dropout/Example.cpp
