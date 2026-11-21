//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.17] cublasDestroy
//! ============================================================================
/// Index category: Kernel and BLAS
/// Header / Library: <cublas_v2.h> · cuBLAS

//! Signature / Prototype
/// cublasStatus_t CUBLASWINAPI cublasDestroy(cublasHandle_t handle);

//! Definition and cost
/// Destroys cuBLAS context resources. This operation can synchronize.

//! Parameters, return value and failure states
/// Pass the owning handle after its work and users are finished.
/// Returns cuBLAS status.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_17
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.17-cublasDestroy/Example.cu
