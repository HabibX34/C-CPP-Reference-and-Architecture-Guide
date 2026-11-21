//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.16] CUDA EP
//! ============================================================================
/// Index category: Runtime Providers
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// SessionOptions& AppendExecutionProvider_CUDA(const OrtCUDAProviderOptions& provider_options);

//! Definition and cost
/// Adds NVIDIA CUDA execution for supported graph partitions. Host and GPU package versions must
/// match.

//! Parameters, return value and failure states
/// Use a CUDA-enabled ONNX Runtime package and compatible CUDA/cuDNN. Set device and memory
/// options for the target.
/// Returns the options reference or throws on unavailable provider/dependency errors.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_16
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.16-CUDA-EP/Example.cpp
