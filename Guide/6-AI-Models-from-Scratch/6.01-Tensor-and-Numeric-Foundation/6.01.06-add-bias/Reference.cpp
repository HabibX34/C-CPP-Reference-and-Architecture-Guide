//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.01.06] add_bias
//! ============================================================================
/// Index category: Core Operations
/// Header / Library: math.hpp · guide C++20 CPU tensor kernels

//! Signature / Prototype
/// Tensor add_bias(const Tensor& x, std::span<const double> bias);

//! Definition and cost
/// Broadcasts a bias vector across matrix rows. This is the affine offset in a dense layer.

//! Parameters, return value and failure states
/// Supply one bias per output column. The sample returns a fresh tensor.
/// Returns the biased tensor or throws on length mismatch.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_01_06
//# Complete program: Guide/6-AI-Models-from-Scratch/6.01-Tensor-and-Numeric-Foundation/6.01.06-add-bias/Example.cpp
