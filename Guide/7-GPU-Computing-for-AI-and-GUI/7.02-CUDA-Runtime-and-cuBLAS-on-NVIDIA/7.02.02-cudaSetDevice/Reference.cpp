//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.02] cudaSetDevice
//! ============================================================================
/// Index category: Device and Memory
/// Header / Library: <cuda_runtime.h> · NVIDIA CUDA Runtime

//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaSetDevice(int device);

//! Definition and cost
/// Selects the current CUDA device for the calling host thread. The runtime can initialize device
/// state.

//! Parameters, return value and failure states
/// Pass a valid visible ordinal. Associate subsequent allocations and streams with that device.
/// Returns cudaSuccess or an error. Different worker threads need an intentional device policy.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_02
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.02-cudaSetDevice/Example.cu
