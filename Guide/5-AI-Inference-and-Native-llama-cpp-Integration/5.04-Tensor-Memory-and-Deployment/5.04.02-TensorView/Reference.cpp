//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.04.02] TensorView
//! ============================================================================
/// Index category: Shape, Strides and Ownership
/// Header / Library: main.cpp · guide C++20 tensor and deployment contracts

//! Signature / Prototype
/// struct TensorView;

//! Definition and cost
/// Borrows byte storage together with shape and dtype. The owning buffer and its backing
/// allocation must outlive use.

//! Parameters, return value and failure states
/// Supply compatible contiguous bytes and metadata. Noncontiguous layouts need explicit stride
/// support or a copy.
/// Provides a checked view without transferring ownership.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_5_04_02
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.04-Tensor-Memory-and-Deployment/5.04.02-TensorView/Example.cpp
