//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.06] cudaStreamCreate
//! ============================================================================
/// Index category: Transfer and Streams
/// Header / Library: <cuda_runtime.h> · NVIDIA CUDA Runtime

//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaStreamCreate(cudaStream_t* pStream);

//! Definition and cost
/// Creates an explicit stream with ordered commands. Default-stream interaction depends on
/// configuration.

//! Parameters, return value and failure states
/// Pass output storage and use a consistent stream for the dependent steps.
/// Returns status and a stream on success.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_06
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.06-cudaStreamCreate/Example.cu
