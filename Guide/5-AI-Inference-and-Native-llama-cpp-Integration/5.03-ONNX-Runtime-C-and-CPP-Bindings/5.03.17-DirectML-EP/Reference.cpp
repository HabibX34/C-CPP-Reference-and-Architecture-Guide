//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.17] DirectML EP
//! ============================================================================
/// Index category: Runtime Providers
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// OrtStatus* ORT_API_CALL OrtSessionOptionsAppendExecutionProvider_DML(OrtSessionOptions* options, int device_id) NO_EXCEPTION;

//! Definition and cost
/// Adds DirectML execution on a compatible Windows adapter. Provider settings have restrictions
/// on session execution and memory patterns.

//! Parameters, return value and failure states
/// Use a DirectML-enabled package. Disable memory patterns and use sequential execution as
/// documented.
/// Returns null status on success or a status to release.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_17
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.17-DirectML-EP/Example.cpp
