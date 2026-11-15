//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.04] cudaFree
//! ============================================================================
/// Index category: Device and Memory
/// Header / Library: <cuda_runtime.h> · NVIDIA CUDA Runtime

//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaFree(void* devPtr);

//! Definition and cost
/// Releases an owned CUDA allocation. Synchronization behavior depends on the allocation and API
/// family.

//! Parameters, return value and failure states
/// Quiesce in-flight consumers under the relevant stream contract. Pass a compatible allocation
/// pointer.
/// Returns CUDA status. Do not reuse addresses after release.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_04
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.04-cudaFree/Example.cu
