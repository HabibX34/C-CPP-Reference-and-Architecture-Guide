//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.04.06] DeviceTensorLease
//! ============================================================================
/// Index category: Validation and Transfer
/// Header / Library: main.cpp · guide C++20 tensor and deployment contracts

//! Signature / Prototype
/// class DeviceTensorLease;

//! Definition and cost
/// Keeps a backing owner pinned through an asynchronous completion future. The example uses a CPU
/// future as a completion adapter.

//! Parameters, return value and failure states
/// Move a non-null resource owner and a valid fence-like future into the lease. Release on a
/// worker that can wait.
/// The lease blocks at release if completion has not arrived. Provider-specific error handling
/// remains separate.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_5_04_06
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.04-Tensor-Memory-and-Deployment/5.04.06-DeviceTensorLease/Example.cpp
