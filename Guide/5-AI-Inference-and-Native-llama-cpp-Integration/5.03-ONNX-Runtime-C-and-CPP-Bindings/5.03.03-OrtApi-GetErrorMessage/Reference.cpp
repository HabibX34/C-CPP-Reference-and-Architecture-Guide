//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.03] OrtApi::GetErrorMessage
//! ============================================================================
/// Index category: Versioned API Table
/// Header / Library: <onnxruntime_c_api.h> · onnxruntime shared library

//! Signature / Prototype
/// const char* (ORT_API_CALL* GetErrorMessage)(const OrtStatus* status) NO_EXCEPTION;

//! Definition and cost
/// Returns the diagnostic string stored inside an OrtStatus.

//! Parameters, return value and failure states
/// Pass a non-null status. Copy any text needed after status release.
/// Returns borrowed text.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_03
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.03-OrtApi-GetErrorMessage/Example.cpp
