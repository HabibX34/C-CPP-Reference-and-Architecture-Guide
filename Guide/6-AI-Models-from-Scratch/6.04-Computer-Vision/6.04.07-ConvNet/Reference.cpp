//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.04.07] ConvNet
//! ============================================================================
/// Index category: Convolution and Pooling
/// Header / Library: main.cpp and math.hpp · guide C++20 vision kernels

//! Signature / Prototype
/// struct ConvNet;

//! Definition and cost
/// Combines convolution, ReLU, max pooling and an affine output. Its training step updates both
/// convolution and output weights.

//! Parameters, return value and failure states
/// Pass the fixed-size fixture images and binary targets. Validate shape, calculate logits and
/// backpropagate through saved pooling decisions.
/// Returns a logit or training loss. The fixture distinguishes horizontal and vertical patterns.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_04_07
//# Complete program: Guide/6-AI-Models-from-Scratch/6.04-Computer-Vision/6.04.07-ConvNet/Example.cpp
