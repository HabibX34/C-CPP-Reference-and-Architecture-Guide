//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.05] Ort::Env
//! ============================================================================
/// Index category: Session Setup
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// Env(OrtLoggingLevel logging_level = ORT_LOGGING_LEVEL_WARNING, const char* logid = "");

//! Definition and cost
/// Provides runtime environment and logging state shared by sessions.

//! Parameters, return value and failure states
/// Choose log severity and identifier. Keep the environment alive for its sessions.
/// Constructs an owning wrapper or throws Ort::Exception.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_05
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.05-Ort-Env/Example.cpp
