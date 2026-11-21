//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.10] cudaEventElapsedTime
//! ============================================================================
/// Index category: Timing and Errors
/// Header / Library: <cuda_runtime.h> · NVIDIA CUDA Runtime

//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaEventElapsedTime(float* ms, cudaEvent_t start, cudaEvent_t end);

//! Definition and cost
/// Computes elapsed milliseconds between completed timing events. Other queued activity can
/// affect the interval.

//! Parameters, return value and failure states
/// Use timing-enabled recorded events and ensure completion before reading.
/// Returns status and elapsed time on success.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_10
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.10-cudaEventElapsedTime/Example.cu
