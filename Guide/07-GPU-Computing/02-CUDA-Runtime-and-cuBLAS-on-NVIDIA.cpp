//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02] CUDA Runtime and cuBLAS on NVIDIA
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Device and Memory

//! ================================================================
//! [7.02.01] cudaGetDeviceCount
/// Header / Library  <cuda_runtime.h> · NVIDIA CUDA Runtime
///
//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaGetDeviceCount(int* count);
///
//! Core Definition
/// Reports usable CUDA devices visible to the process under its runtime environment.
//! Parameters and Return Value
/// Pass writable int storage. Treat zero devices or a driver error as a capability result.
/// Returns cudaSuccess or a CUDA error code.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! ================================================================
//! [7.02.02] cudaSetDevice
/// Header / Library  <cuda_runtime.h> · NVIDIA CUDA Runtime
///
//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaSetDevice(int device);
///
//! Core Definition
/// Selects the current CUDA device for the calling host thread. The runtime can initialize device
/// state.
//! Parameters and Return Value
/// Pass a valid visible ordinal. Associate subsequent allocations and streams with that device.
/// Returns cudaSuccess or an error. Different worker threads need an intentional device policy.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! ================================================================
//! [7.02.03] cudaMalloc
/// Header / Library  <cuda_runtime.h> · NVIDIA CUDA Runtime
///
//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaMalloc(void** devPtr, size_t size);
///
//! Core Definition
/// Allocates device storage of the requested byte size. The returned pointer is a device pointer.
//! Parameters and Return Value
/// Pass output storage and a validated byte count. Match the deallocator.
/// Returns status and writes a pointer on success. Allocation can fail even below a nominal
/// free-memory figure.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! ================================================================
//! [7.02.04] cudaFree
/// Header / Library  <cuda_runtime.h> · NVIDIA CUDA Runtime
///
//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaFree(void* devPtr);
///
//! Core Definition
/// Releases an owned CUDA allocation. Synchronization behavior depends on the allocation and API
/// family.
//! Parameters and Return Value
/// Quiesce in-flight consumers under the relevant stream contract. Pass a compatible allocation
/// pointer.
/// Returns CUDA status. Do not reuse addresses after release.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! Transfer and Streams

//! ================================================================
//! [7.02.05] cudaMemcpyAsync
/// Header / Library  <cuda_runtime.h> · NVIDIA CUDA Runtime
///
//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaMemcpyAsync(void* dst, const void* src, size_t count, enum cudaMemcpyKind kind, cudaStream_t stream = 0);
///
//! Core Definition
/// Queues a transfer on a stream. Page-locked host memory supports the intended asynchronous
/// transfer behavior.
//! Parameters and Return Value
/// Supply accessible source and destination, bytes, direction and stream. Keep both buffers alive
/// until completion.
/// Returns enqueue status. Later synchronization can report asynchronous failure.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! ================================================================
//! [7.02.06] cudaStreamCreate
/// Header / Library  <cuda_runtime.h> · NVIDIA CUDA Runtime
///
//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaStreamCreate(cudaStream_t* pStream);
///
//! Core Definition
/// Creates an explicit stream with ordered commands. Default-stream interaction depends on
/// configuration.
//! Parameters and Return Value
/// Pass output storage and use a consistent stream for the dependent steps.
/// Returns status and a stream on success.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! ================================================================
//! [7.02.07] cudaStreamSynchronize
/// Header / Library  <cuda_runtime.h> · NVIDIA CUDA Runtime
///
//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaStreamSynchronize(cudaStream_t stream);
///
//! Core Definition
/// Waits for prior work in the stream. It can surface asynchronous execution errors.
//! Parameters and Return Value
/// Pass the active stream. Use on a worker or validation path when blocking is acceptable.
/// Returns CUDA status. A successful wait makes the expected completed copies available.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! ================================================================
//! [7.02.08] cudaStreamDestroy
/// Header / Library  <cuda_runtime.h> · NVIDIA CUDA Runtime
///
//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaStreamDestroy(cudaStream_t stream);
///
//! Core Definition
/// Releases stream ownership. Pending work and lifetime follow the documented runtime rules.
//! Parameters and Return Value
/// Finish and retire resources before destroying the stream in this example.
/// Returns CUDA status.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! Timing and Errors

//! ================================================================
//! [7.02.09] cudaEventRecord
/// Header / Library  <cuda_runtime.h> · NVIDIA CUDA Runtime
///
//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaEventRecord(cudaEvent_t event, cudaStream_t stream = 0);
///
//! Core Definition
/// Inserts a record operation into a stream for dependency or timing use.
//! Parameters and Return Value
/// Pass a live event and compatible stream. Record both timing events around the measured commands.
/// Returns enqueue status. Event completion occurs later.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! ================================================================
//! [7.02.10] cudaEventElapsedTime
/// Header / Library  <cuda_runtime.h> · NVIDIA CUDA Runtime
///
//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaEventElapsedTime(float* ms, cudaEvent_t start, cudaEvent_t end);
///
//! Core Definition
/// Computes elapsed milliseconds between completed timing events. Other queued activity can affect
/// the interval.
//! Parameters and Return Value
/// Use timing-enabled recorded events and ensure completion before reading.
/// Returns status and elapsed time on success.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! ================================================================
//! [7.02.11] cudaGetLastError
/// Header / Library  <cuda_runtime.h> · NVIDIA CUDA Runtime
///
//! Signature / Prototype
/// cudaError_t CUDARTAPI cudaGetLastError(void);
///
//! Core Definition
/// Reads and resets the CUDA runtime's last error for the calling host thread.
//! Parameters and Return Value
/// Call after a kernel launch to diagnose immediate launch failure. Check synchronization
/// separately for execution failure.
/// Returns the remembered error or cudaSuccess.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! ================================================================
//! [7.02.12] cudaGetErrorString
/// Header / Library  <cuda_runtime.h> · NVIDIA CUDA Runtime
///
//! Signature / Prototype
/// const char* CUDARTAPI cudaGetErrorString(cudaError_t error);
///
//! Core Definition
/// Maps a CUDA runtime error to a textual description.
//! Parameters and Return Value
/// Pass the original CUDA status. Keep cuBLAS status in its own domain.
/// Returns borrowed diagnostic text.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! Kernel and BLAS

//! ================================================================
//! [7.02.13] gemm_tiled_kernel
/// Header / Library  <cuda_runtime.h> · NVIDIA CUDA Runtime
///
//! Signature / Prototype
/// __global__ void gemm_tiled_kernel(const float* a, const float* b, float* c, int m, int k, int n);
///
//! Core Definition
/// Loads tiles into block shared memory and reuses them for multiply-accumulate. Bounds checks
/// handle dimensions not divisible by tile size.
//! Parameters and Return Value
/// Launch the matching tile block size with A and B in row-major order. Every thread reaches block
/// synchronization.
/// Writes output elements. Inspect immediate launch status and stream completion.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! ================================================================
//! [7.02.14] cublasCreate
/// Header / Library  <cublas_v2.h> · cuBLAS
///
//! Signature / Prototype
/// cublasStatus_t CUBLASWINAPI cublasCreate(cublasHandle_t* handle);
///
//! Core Definition
/// Creates cuBLAS context state for the current device. It can allocate internal resources.
//! Parameters and Return Value
/// Pass output storage after device selection. Reuse the handle for multiple calls.
/// Returns a cuBLAS status and initializes the handle on success.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! ================================================================
//! [7.02.15] cublasSetStream
/// Header / Library  <cublas_v2.h> · cuBLAS
///
//! Signature / Prototype
/// cublasStatus_t CUBLASWINAPI cublasSetStream(cublasHandle_t handle, cudaStream_t streamId);
///
//! Core Definition
/// Sets the stream used by subsequent operations on the handle. Stream changes also affect
/// configured workspace as documented.
//! Parameters and Return Value
/// Pass a live context and compatible stream. Avoid mutating a shared handle concurrently.
/// Returns cuBLAS status.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! ================================================================
//! [7.02.16] cublasSgemm
/// Header / Library  <cublas_v2.h> · cuBLAS
///
//! Signature / Prototype
/// cublasStatus_t CUBLASWINAPI cublasSgemm(cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb, int m, int n, int k, const float* alpha, const float* A, int lda, const float* B, int ldb, const float* beta, float* C, int ldc);
///
//! Core Definition
/// Queues single-precision GEMM using cuBLAS column-major interpretation. The row-major example
/// computes C-transpose by reversing the operands.
//! Parameters and Return Value
/// Pass dimensions, leading dimensions, compatible pointers and scalars under the handle's pointer
/// mode.
/// Returns library status. Wait for execution and compare the output using a tolerance.
//# Complete example  Guide/Examples/cuda_gemm/main.cu

//! ================================================================
//! [7.02.17] cublasDestroy
/// Header / Library  <cublas_v2.h> · cuBLAS
///
//! Signature / Prototype
/// cublasStatus_t CUBLASWINAPI cublasDestroy(cublasHandle_t handle);
///
//! Core Definition
/// Destroys cuBLAS context resources. This operation can synchronize.
//! Parameters and Return Value
/// Pass the owning handle after its work and users are finished.
/// Returns cuBLAS status.
//# Complete example  Guide/Examples/cuda_gemm/main.cu
