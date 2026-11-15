//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.14] cublasCreate
//! ============================================================================
/// Index category: Kernel and BLAS
/// Header / Library: <cublas_v2.h> · cuBLAS

//! Signature / Prototype
/// cublasStatus_t CUBLASWINAPI cublasCreate(cublasHandle_t* handle);

//! Definition and cost
/// Creates cuBLAS context state for the current device. It can allocate internal resources.

//! Parameters, return value and failure states
/// Pass output storage after device selection. Reuse the handle for multiple calls.
/// Returns a cuBLAS status and initializes the handle on success.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_14
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.14-cublasCreate/Example.cu
