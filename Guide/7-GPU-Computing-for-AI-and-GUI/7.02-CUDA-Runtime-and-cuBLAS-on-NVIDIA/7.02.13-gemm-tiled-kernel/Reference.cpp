//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.13] gemm_tiled_kernel
//! ============================================================================
/// Index category: Kernel and BLAS
/// Header / Library: <cuda_runtime.h> · NVIDIA CUDA Runtime

//! Signature / Prototype
/// __global__ void gemm_tiled_kernel(const float* a, const float* b, float* c, int m, int k, int n);

//! Definition and cost
/// Loads tiles into block shared memory and reuses them for multiply-accumulate. Bounds checks
/// handle dimensions not divisible by tile size.

//! Parameters, return value and failure states
/// Launch the matching tile block size with A and B in row-major order. Every thread reaches
/// block synchronization.
/// Writes output elements. Inspect immediate launch status and stream completion.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_13
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.13-gemm-tiled-kernel/Example.cu
