//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.04.08] intersection_over_union
//! ============================================================================
/// Index category: Detection and Evaluation
/// Header / Library: main.cpp and math.hpp · guide C++20 vision kernels

//! Signature / Prototype
/// double intersection_over_union(const Box& a, const Box& b);

//! Definition and cost
/// Computes intersection area divided by union area for axis-aligned boxes.

//! Parameters, return value and failure states
/// Use consistent coordinates and finite nonnegative box areas. Convert model outputs to one
/// coordinate system.
/// Returns overlap in [0,1]. A zero union yields zero in this example.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_04_08
//# Complete program: Guide/6-AI-Models-from-Scratch/6.04-Computer-Vision/6.04.08-intersection-over-union/Example.cpp
