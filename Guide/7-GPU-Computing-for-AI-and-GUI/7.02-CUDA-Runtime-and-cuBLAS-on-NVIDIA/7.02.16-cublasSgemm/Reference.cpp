//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.16] cublasSgemm
//! ============================================================================
/// Index category: Kernel and BLAS
/// Header / Library: <cublas_v2.h> · cuBLAS

//! Signature / Prototype
/// cublasStatus_t CUBLASWINAPI cublasSgemm(cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb, int m, int n, int k, const float* alpha, const float* A, int lda, const float* B, int ldb, const float* beta, float* C, int ldc);

//! Definition and cost
/// Queues single-precision GEMM using cuBLAS column-major interpretation. The row-major example
/// computes C-transpose by reversing the operands.

//! Parameters, return value and failure states
/// Pass dimensions, leading dimensions, compatible pointers and scalars under the handle's
/// pointer mode.
/// Returns library status. Wait for execution and compare the output using a tolerance.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_16
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.16-cublasSgemm/Example.cu
