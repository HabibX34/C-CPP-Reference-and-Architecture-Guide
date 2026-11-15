//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.02] OrtApiBase::GetApi
//! ============================================================================
/// Index category: Versioned API Table
/// Header / Library: <onnxruntime_c_api.h> · onnxruntime shared library

//! Signature / Prototype
/// const OrtApi* (ORT_API_CALL* GetApi)(uint32_t version) NO_EXCEPTION;

//! Definition and cost
/// Negotiates access to a particular C API table layout.

//! Parameters, return value and failure states
/// Pass ORT_API_VERSION from the header used at compile time.
/// Returns a borrowed table or null for an unsupported version.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_02
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.02-OrtApiBase-GetApi/Example.cpp
