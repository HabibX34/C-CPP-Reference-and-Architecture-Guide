//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.04.05] TensorValidator
//! ============================================================================
/// Index category: Validation and Transfer
/// Header / Library: main.cpp · guide C++20 tensor and deployment contracts

//! Signature / Prototype
/// struct TensorValidator;

//! Definition and cost
/// Compares expected element count, type width and exact contiguous byte length.

//! Parameters, return value and failure states
/// Pass a view and an application size cap. Validate before native API calls.
/// Returns success or throws when shape and storage disagree.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_5_04_05
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.04-Tensor-Memory-and-Deployment/5.04.05-TensorValidator/Example.cpp
