//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.07] cudaStreamSynchronize
//! ============================================================================
/// Index category: Transfer and Streams
/// Header / Library: <cuda_runtime.h> · NVIDIA CUDA Runtime

//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaStreamSynchronize(cudaStream_t stream);

//! Definition and cost
/// Waits for prior work in the stream. It can surface asynchronous execution errors.

//! Parameters, return value and failure states
/// Pass the active stream. Use on a worker or validation path when blocking is acceptable.
/// Returns CUDA status. A successful wait makes the expected completed copies available.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_07
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.07-cudaStreamSynchronize/Example.cu
