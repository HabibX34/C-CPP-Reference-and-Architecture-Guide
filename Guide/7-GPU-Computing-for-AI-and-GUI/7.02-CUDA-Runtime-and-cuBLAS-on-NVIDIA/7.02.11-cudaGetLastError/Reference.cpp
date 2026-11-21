//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.11] cudaGetLastError
//! ============================================================================
/// Index category: Timing and Errors
/// Header / Library: <cuda_runtime.h> · NVIDIA CUDA Runtime

//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaGetLastError(void);

//! Definition and cost
/// Reads and resets the CUDA runtime's last error for the calling host thread.

//! Parameters, return value and failure states
/// Call after a kernel launch to diagnose immediate launch failure. Check synchronization
/// separately for execution failure.
/// Returns the remembered error or cudaSuccess.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_11
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.11-cudaGetLastError/Example.cu
