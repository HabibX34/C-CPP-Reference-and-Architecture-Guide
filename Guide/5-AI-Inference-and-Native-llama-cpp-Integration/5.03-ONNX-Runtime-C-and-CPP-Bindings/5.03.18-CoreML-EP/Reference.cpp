//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.18] CoreML EP
//! ============================================================================
/// Index category: Runtime Providers
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// OrtStatus* ORT_API_CALL OrtSessionOptionsAppendExecutionProvider_CoreML(OrtSessionOptions* options, uint32_t coreml_flags) NO_EXCEPTION;

//! Definition and cost
/// Adds Core ML execution for compatible Apple platforms and graph partitions. Actual hardware
/// use depends on the provider and compute-unit policy.

//! Parameters, return value and failure states
/// Use a CoreML-enabled package and appropriate flags. Test models with the intended deployment
/// target.
/// Returns null on success or a status describing the registration failure.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_18
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.18-CoreML-EP/Example.cpp
