//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.11] Ort::Value::GetTensorData
//! ============================================================================
/// Index category: Tensor Wrapping and Output
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// template<typename R> const R* GetTensorData() const;

//! Definition and cost
/// Borrows the backing pointer of a tensor value. The typed helper does not perform a general
/// dtype conversion.

//! Parameters, return value and failure states
/// Confirm tensor kind, dtype, element count and CPU accessibility first. Keep the value alive.
/// Returns a borrowed pointer. A device pointer cannot be read as host memory.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_11
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.11-Ort-Value-GetTensorData/Example.cpp
