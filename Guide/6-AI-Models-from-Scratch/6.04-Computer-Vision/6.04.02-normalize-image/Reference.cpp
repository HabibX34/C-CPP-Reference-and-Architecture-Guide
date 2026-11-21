//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.04.02] normalize_image
//! ============================================================================
/// Index category: Data and Layout
/// Header / Library: main.cpp and math.hpp · guide C++20 vision kernels

//! Signature / Prototype
/// Tensor normalize_image(const Tensor& image, double mean, double scale);

//! Definition and cost
/// Applies (pixel-mean)/scale to each element. Frozen training statistics should be reused for
/// validation.

//! Parameters, return value and failure states
/// Pass a finite mean and positive finite scale.
/// Returns a normalized image tensor.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_04_02
//# Complete program: Guide/6-AI-Models-from-Scratch/6.04-Computer-Vision/6.04.02-normalize-image/Example.cpp
