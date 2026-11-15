//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.04] OrtApi::ReleaseStatus
//! ============================================================================
/// Index category: Versioned API Table
/// Header / Library: <onnxruntime_c_api.h> · onnxruntime shared library

//! Signature / Prototype
/// void (ORT_API_CALL* ReleaseStatus)(OrtStatus* input) NO_EXCEPTION;

//! Definition and cost
/// Releases a status object returned by a failed API call.

//! Parameters, return value and failure states
/// Pass the owned failure status after reading diagnostic fields.
/// Returns void. A null status represents success in APIs that return OrtStatus*.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_04
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.04-OrtApi-ReleaseStatus/Example.cpp
