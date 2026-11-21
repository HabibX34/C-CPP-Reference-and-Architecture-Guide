//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.04.05] conv2d_backward
//! ============================================================================
/// Index category: Convolution and Pooling
/// Header / Library: main.cpp and math.hpp · guide C++20 vision kernels

//! Signature / Prototype
/// ConvGrad conv2d_backward(const Tensor& x, const Tensor& kernel, const Tensor& dy);

//! Definition and cost
/// Accumulates input and kernel gradients using the forward indexing map. Each output adjoint
/// contributes to all receptive-field operands.

//! Parameters, return value and failure states
/// Pass the exact forward input, weights and output adjoints. Validate dy dimensions.
/// Returns input and kernel adjoint matrices.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_04_05
//# Complete program: Guide/6-AI-Models-from-Scratch/6.04-Computer-Vision/6.04.05-conv2d-backward/Example.cpp
