//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.09] Ort::MemoryInfo::CreateCpu
//! ============================================================================
/// Index category: Tensor Wrapping and Output
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// static MemoryInfo CreateCpu(OrtAllocatorType type, OrtMemType mem_type);

//! Definition and cost
/// Constructs memory-placement metadata for CPU tensors. It does not allocate the tensor's
/// storage.

//! Parameters, return value and failure states
/// Choose the allocator and memory type expected by the target API.
/// Returns an owning MemoryInfo wrapper or throws.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_09
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.09-Ort-MemoryInfo-CreateCpu/Example.cpp
