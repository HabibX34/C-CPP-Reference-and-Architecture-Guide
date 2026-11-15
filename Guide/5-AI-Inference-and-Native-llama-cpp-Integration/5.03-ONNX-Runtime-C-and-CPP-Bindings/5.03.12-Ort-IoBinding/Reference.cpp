//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.12] Ort::IoBinding
//! ============================================================================
/// Index category: Device Binding
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// explicit IoBinding(Session& session);

//! Definition and cost
/// Associates prebound inputs and output placement with a session. It can avoid avoidable
/// host/device copies.

//! Parameters, return value and failure states
/// Pass a session and retain all bound buffers for the binding and run.
/// Constructs a binding or throws. Clear/rebind when shapes or ownership change.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_12
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.12-Ort-IoBinding/Example.cpp
