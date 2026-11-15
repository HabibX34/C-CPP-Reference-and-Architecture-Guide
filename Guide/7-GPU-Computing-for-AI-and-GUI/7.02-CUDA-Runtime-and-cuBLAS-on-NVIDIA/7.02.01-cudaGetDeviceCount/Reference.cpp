//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.01] cudaGetDeviceCount
//! ============================================================================
/// Index category: Device and Memory
/// Header / Library: <cuda_runtime.h> · NVIDIA CUDA Runtime

//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaGetDeviceCount(int* count);

//! Definition and cost
/// Reports usable CUDA devices visible to the process under its runtime environment.

//! Parameters, return value and failure states
/// Pass writable int storage. Treat zero devices or a driver error as a capability result.
/// Returns cudaSuccess or a CUDA error code.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_01
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.01-cudaGetDeviceCount/Example.cu
