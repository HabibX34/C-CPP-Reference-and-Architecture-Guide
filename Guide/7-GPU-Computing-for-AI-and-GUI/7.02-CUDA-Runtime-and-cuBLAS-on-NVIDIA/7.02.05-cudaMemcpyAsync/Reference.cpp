//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.05] cudaMemcpyAsync
//! ============================================================================
/// Index category: Transfer and Streams
/// Header / Library: <cuda_runtime.h> · NVIDIA CUDA Runtime

//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaMemcpyAsync(void* dst, const void* src, size_t count, enum cudaMemcpyKind kind, cudaStream_t stream = 0);

//! Definition and cost
/// Queues a transfer on a stream. Page-locked host memory supports the intended asynchronous
/// transfer behavior.

//! Parameters, return value and failure states
/// Supply accessible source and destination, bytes, direction and stream. Keep both buffers alive
/// until completion.
/// Returns enqueue status. Later synchronization can report asynchronous failure.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_05
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.05-cudaMemcpyAsync/Example.cu
