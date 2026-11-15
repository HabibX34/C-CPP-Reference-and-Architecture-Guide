//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.04.03] TensorBuffer
//! ============================================================================
/// Index category: Shape, Strides and Ownership
/// Header / Library: main.cpp · guide C++20 tensor and deployment contracts

//! Signature / Prototype
/// struct TensorBuffer;

//! Definition and cost
/// Owns a CPU tensor backing store and shape metadata. It can return views and keeps typed
/// alignment through a vector of floats.

//! Parameters, return value and failure states
/// Allocate after validating the count and byte budget. Do not resize while outstanding borrowers
/// exist.
/// Returns an owning buffer or raises allocation/validation errors.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_5_04_03
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.04-Tensor-Memory-and-Deployment/5.04.03-TensorBuffer/Example.cpp
