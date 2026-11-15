//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.14] Ort::IoBinding::BindOutput
//! ============================================================================
/// Index category: Device Binding
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// void BindOutput(const char* name, const OrtMemoryInfo*);

//! Definition and cost
/// Requests output allocation in the given memory placement. Another overload binds a concrete
/// output Value.

//! Parameters, return value and failure states
/// Pass the output name and a compatible placement descriptor. For dynamic output use allocation
/// by the runtime.
/// Returns void or throws. Fetch the owned result values after execution.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_14
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.14-Ort-IoBinding-BindOutput/Example.cpp
