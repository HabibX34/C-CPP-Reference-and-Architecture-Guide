//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.03] cudaMalloc
//! ============================================================================
/// Index category: Device and Memory
/// Header / Library: <cuda_runtime.h> · NVIDIA CUDA Runtime

//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaMalloc(void** devPtr, size_t size);

//! Definition and cost
/// Allocates device storage of the requested byte size. The returned pointer is a device pointer.

//! Parameters, return value and failure states
/// Pass output storage and a validated byte count. Match the deallocator.
/// Returns status and writes a pointer on success. Allocation can fail even below a nominal
/// free-memory figure.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_03
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.03-cudaMalloc/Example.cu
