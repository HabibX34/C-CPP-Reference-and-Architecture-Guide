//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.09] cudaEventRecord
//! ============================================================================
/// Index category: Timing and Errors
/// Header / Library: <cuda_runtime.h> · NVIDIA CUDA Runtime

//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaEventRecord(cudaEvent_t event, cudaStream_t stream = 0);

//! Definition and cost
/// Inserts a record operation into a stream for dependency or timing use.

//! Parameters, return value and failure states
/// Pass a live event and compatible stream. Record both timing events around the measured
/// commands.
/// Returns enqueue status. Event completion occurs later.

//! Platform and build
/// Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// From the repository root: cmake --build build --target guide_7_02_09
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.02-CUDA-Runtime-and-cuBLAS-on-NVIDIA/7.02.09-cudaEventRecord/Example.cu
