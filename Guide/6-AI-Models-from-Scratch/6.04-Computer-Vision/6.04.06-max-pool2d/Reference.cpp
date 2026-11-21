//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.04.06] max_pool2d
//! ============================================================================
/// Index category: Convolution and Pooling
/// Header / Library: main.cpp and math.hpp · guide C++20 vision kernels

//! Signature / Prototype
/// Pool max_pool2d(const Tensor& x);

//! Definition and cost
/// Applies 2×2 stride-two max pooling and stores an argmax index per output for backpropagation.

//! Parameters, return value and failure states
/// Pass even dimensions at least two. Use a deterministic tie policy.
/// Returns pooled values and the selected indices. Backprop sends gradients to the saved choices.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_04_06
//# Complete program: Guide/6-AI-Models-from-Scratch/6.04-Computer-Vision/6.04.06-max-pool2d/Example.cpp
