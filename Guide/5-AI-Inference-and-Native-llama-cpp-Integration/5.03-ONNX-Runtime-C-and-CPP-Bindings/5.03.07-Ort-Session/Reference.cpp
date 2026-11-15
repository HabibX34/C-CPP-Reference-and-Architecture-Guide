//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.07] Ort::Session
//! ============================================================================
/// Index category: Session Setup
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// Session(const Env& env, const ORTCHAR_T* model_path, const SessionOptions& options);

//! Definition and cost
/// Loads a model and builds an executable graph/session using the configured providers.

//! Parameters, return value and failure states
/// Use a platform-native path and environment with sufficient lifetime. Validate model metadata
/// and expected I/O.
/// Constructs a session or throws. Destroy it before its environment.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_07
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.07-Ort-Session/Example.cpp
