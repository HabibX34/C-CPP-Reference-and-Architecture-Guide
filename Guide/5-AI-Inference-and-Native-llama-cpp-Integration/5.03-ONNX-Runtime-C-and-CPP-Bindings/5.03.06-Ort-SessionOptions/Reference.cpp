//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.06] Ort::SessionOptions
//! ============================================================================
/// Index category: Session Setup
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// SessionOptions();

//! Definition and cost
/// Holds graph, threading and execution-provider configuration for session construction.

//! Parameters, return value and failure states
/// Create options and append available providers in deliberate priority order. Configure fallback
/// policy.
/// Constructs a wrapper. Provider registration and setting calls can throw.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_06
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.06-Ort-SessionOptions/Example.cpp
