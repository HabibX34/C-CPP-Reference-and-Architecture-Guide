//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.01.04] strided_view
//! ============================================================================
/// Index category: CPU Tensor API
/// Header / Library: math.hpp · guide C++20 CPU tensor kernels

//! Signature / Prototype
/// struct strided_view;

//! Definition and cost
/// Maps two logical indices through explicit row and column strides over borrowed storage. A
/// transpose can be a view.

//! Parameters, return value and failure states
/// Supply valid extents and positive strides. Check the largest reachable index and keep the
/// owner live.
/// Returns a referenced value. Out-of-range geometry is rejected.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_01_04
//# Complete program: Guide/6-AI-Models-from-Scratch/6.01-Tensor-and-Numeric-Foundation/6.01.04-strided-view/Example.cpp
