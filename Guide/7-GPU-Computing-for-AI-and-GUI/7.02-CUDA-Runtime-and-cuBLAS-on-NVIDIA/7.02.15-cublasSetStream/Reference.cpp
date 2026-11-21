//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.15] cublasSetStream
//! ============================================================================
/// Index category: Kernel and BLAS
/// Header / Library: <cublas_v2.h> · cuBLAS

//! Signature / Prototype
/// cublasStatus_t CUBLASWINAPI cublasSetStream(cublasHandle_t handle, cudaStream_t streamId);

//! Definition and cost
/// Sets the stream used by subsequent operations on the handle. Stream changes also affect
/// configured workspace as documented.

//! Parameters, return value and failure states
/// Pass a live context and compatible stream. Avoid mutating a shared handle concurrently.
/// Returns cuBLAS status.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_15
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.15-cublasSetStream/Example.cu
