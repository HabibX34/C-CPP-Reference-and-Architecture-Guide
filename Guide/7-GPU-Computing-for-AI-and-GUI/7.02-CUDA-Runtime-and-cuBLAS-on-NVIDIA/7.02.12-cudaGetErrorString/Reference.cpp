//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.12] cudaGetErrorString
//! ============================================================================
/// Index category: Timing and Errors
/// Header / Library: <cuda_runtime.h> · NVIDIA CUDA Runtime

//! Signature / Prototype
/// const char* CUDARTAPI cudaGetErrorString(cudaError_t error);

//! Definition and cost
/// Maps a CUDA runtime error to a textual description.

//! Parameters, return value and failure states
/// Pass the original CUDA status. Keep cuBLAS status in its own domain.
/// Returns borrowed diagnostic text.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_12
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.12-cudaGetErrorString/Example.cu
