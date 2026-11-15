//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.03.10] confusion_matrix
//! ============================================================================
/// Index category: Diagnostics and Metrics
/// Header / Library: main.cpp and tape.hpp · guide C++20 model definitions

//! Signature / Prototype
/// std::array<int, 4> confusion_matrix(std::span<const int> prediction, std::span<const int> target);

//! Definition and cost
/// Counts binary labels in truth-major order [TN, FP, FN, TP].

//! Parameters, return value and failure states
/// Pass aligned binary labels. Reject out-of-domain values.
/// Returns four counts. Use the denominators appropriate to the metric.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_03_10
//# Complete program: Guide/6-AI-Models-from-Scratch/6.03-Linear-Models-and-Deep-Networks/6.03.10-confusion-matrix/Example.cpp
