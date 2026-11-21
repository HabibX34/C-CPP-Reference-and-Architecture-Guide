//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.03.07] MLP
//! ============================================================================
/// Index category: Dense Layers and Activations
/// Header / Library: main.cpp and tape.hpp · guide C++20 model definitions

//! Signature / Prototype
/// struct MLP;

//! Definition and cost
/// Composes dense layers and nonlinearities to learn a nonlinear decision boundary. The lab uses
/// XOR.

//! Parameters, return value and failure states
/// Initialize weights, compute logits and backpropagate the mean binary loss. Hold out evaluation
/// conditions before increasing scale.
/// Returns logits. All trainable parameters receive gradients through the tape.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_03_07
//# Complete program: Guide/6-AI-Models-from-Scratch/6.03-Linear-Models-and-Deep-Networks/6.03.07-MLP/Example.cpp
