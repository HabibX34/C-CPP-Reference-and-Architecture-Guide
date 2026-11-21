//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.10] Ort::Value::CreateTensor
//! ============================================================================
/// Index category: Tensor Wrapping and Output
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// template<typename T> static Value CreateTensor(const OrtMemoryInfo* info, T* p_data, size_t p_data_element_count, const int64_t* shape, size_t shape_len);

//! Definition and cost
/// Wraps an existing typed buffer as a tensor using declared shape and memory placement.

//! Parameters, return value and failure states
/// Pass the correct element count, live aligned buffer and shape. Non-CPU storage needs its
/// provider's memory metadata.
/// Returns a value wrapper that borrows the caller's data in this overload. Wrong lengths or
/// shapes can fail.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_10
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.10-Ort-Value-CreateTensor/Example.cpp
