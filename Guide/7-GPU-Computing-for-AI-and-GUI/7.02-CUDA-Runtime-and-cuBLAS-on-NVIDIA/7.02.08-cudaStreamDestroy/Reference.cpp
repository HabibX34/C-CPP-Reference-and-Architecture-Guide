//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.08] cudaStreamDestroy
//! ============================================================================
/// Index category: Transfer and Streams
/// Header / Library: <cuda_runtime.h> · NVIDIA CUDA Runtime

//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaStreamDestroy(cudaStream_t stream);

//! Definition and cost
/// Releases stream ownership. Pending work and lifetime follow the documented runtime rules.

//! Parameters, return value and failure states
/// Finish and retire resources before destroying the stream in this example.
/// Returns CUDA status.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_08
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.08-cudaStreamDestroy/Example.cu
