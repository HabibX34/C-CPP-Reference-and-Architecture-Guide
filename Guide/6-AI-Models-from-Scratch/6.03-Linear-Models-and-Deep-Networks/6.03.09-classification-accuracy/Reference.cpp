//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.03.09] classification_accuracy
//! ============================================================================
/// Index category: Diagnostics and Metrics
/// Header / Library: main.cpp and tape.hpp · guide C++20 model definitions

//! Signature / Prototype
/// double classification_accuracy(std::span<const int> prediction, std::span<const int> target);

//! Definition and cost
/// Measures the fraction of identical predicted and true classes. Class imbalance can obscure
/// failure modes.

//! Parameters, return value and failure states
/// Supply aligned nonempty labels. Use confusion counts for per-class inspection.
/// Returns a fraction in [0,1].

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_03_09
//# Complete program: Guide/6-AI-Models-from-Scratch/6.03-Linear-Models-and-Deep-Networks/6.03.09-classification-accuracy/Example.cpp
