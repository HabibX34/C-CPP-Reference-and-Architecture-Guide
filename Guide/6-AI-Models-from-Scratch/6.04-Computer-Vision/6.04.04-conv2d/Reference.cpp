//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.04.04] conv2d
//! ============================================================================
/// Index category: Convolution and Pooling
/// Header / Library: main.cpp and math.hpp · guide C++20 vision kernels

//! Signature / Prototype
/// Tensor conv2d(const Tensor& x, const Tensor& kernel);

//! Definition and cost
/// Computes valid one-channel, stride-one cross-correlation. Deep-learning frameworks commonly
/// call this convolution.

//! Parameters, return value and failure states
/// Pass a kernel no larger than the input in either dimension. Generalize padding, channels and
/// stride explicitly.
/// Returns a matrix with dimensions input−kernel+1 per axis.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_04_04
//# Complete program: Guide/6-AI-Models-from-Scratch/6.04-Computer-Vision/6.04.04-conv2d/Example.cpp
