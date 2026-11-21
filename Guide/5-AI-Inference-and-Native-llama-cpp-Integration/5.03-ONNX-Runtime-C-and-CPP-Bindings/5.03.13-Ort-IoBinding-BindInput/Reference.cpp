//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.13] Ort::IoBinding::BindInput
//! ============================================================================
/// Index category: Device Binding
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// void BindInput(const char* name, const Value& value);

//! Definition and cost
/// Binds a named input tensor to the execution. Runtime copies can still occur if provider
/// placement differs.

//! Parameters, return value and failure states
/// Pass an input name and compatible tensor value. Synchronize producer work if using a device
/// buffer.
/// Returns void or throws. Keep input storage valid until the run finishes.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_13
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.13-Ort-IoBinding-BindInput/Example.cpp
