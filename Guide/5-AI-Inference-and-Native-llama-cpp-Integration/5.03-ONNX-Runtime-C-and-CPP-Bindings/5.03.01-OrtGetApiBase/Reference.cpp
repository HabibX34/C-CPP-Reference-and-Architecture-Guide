//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.01] OrtGetApiBase
//! ============================================================================
/// Index category: Versioned API Table
/// Header / Library: <onnxruntime_c_api.h> · onnxruntime shared library

//! Signature / Prototype
/// const OrtApiBase* ORT_API_CALL OrtGetApiBase(void) NO_EXCEPTION;

//! Definition and cost
/// Obtains the stable base entry point for versioned ONNX Runtime API tables.

//! Parameters, return value and failure states
/// Link or load a matching runtime. Request the header's API version from the returned base.
/// Returns a borrowed base pointer.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_01
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.01-OrtGetApiBase/Example.cpp
