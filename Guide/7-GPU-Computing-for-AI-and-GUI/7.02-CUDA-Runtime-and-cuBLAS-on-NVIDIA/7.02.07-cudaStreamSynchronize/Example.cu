//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.02.07] cudaStreamSynchronize — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Allocate device buffers and associate cuBLAS with the same stream as the copies and
/// kernel. The tiled kernel handles edge tiles. CUDA events measure device work; host enqueue
/// time alone is not GPU execution time. Validate the GPU result against the CPU reference.
/// Expected result: The non-tile-aligned product matches the CPU for both GPU paths. The printed
/// time covers the tiled kernel interval.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/cuda_gemm/main.cu
/// Platform: Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// Build target: guide_7_02_07

#include <cmath>
#include <cublas_v2.h>
#include <cuda_runtime.h>
#include <iostream>
#include <stdexcept>
#include <string>

constexpr int tile = 16;
/// [7.02.13] gemm_tiled_kernel: Loads tiles into block shared memory and reuses them for
/// multiply-accumulate. Bounds checks handle dimensions not divisible by tile size.
__global__ void gemm_tiled_kernel(const float *a, const float *b, float *c, int m, int k, int n) {
    /// Shared storage belongs to one thread block; each element is loaded cooperatively.
    __shared__ float as[tile][tile], bs[tile][tile];
    /// A 16x16 block gives one output element to each (x,y) thread.
    const int x = threadIdx.x, y = threadIdx.y;
    /// Block coordinates select the tile; local coordinates select a cell within it.
    const int col = blockIdx.x * tile + x, row = blockIdx.y * tile + y;
    float sum = 0;
    /// Sweep the shared K dimension in chunks of 16, including a partial final tile.
    for (int base = 0; base < k; base += tile) {
        /// A uses row-major row*k+column addressing. Out-of-bounds edge cells become zero.
        as[y][x] = row < m && base + x < k ? a[row * k + base + x] : 0;
        /// B uses row-major row*n+column addressing; each block reuses the loaded values.
        bs[y][x] = col < n && base + y < k ? b[(base + y) * n + col] : 0;
        /// Every thread must reach this barrier before any thread reads the shared tile.
        __syncthreads();
        for (int i = 0; i < tile; ++i)
            /// One thread accumulates its own output cell's dot product in a register.
            sum += as[y][i] * bs[i][x];
        /// Readers must finish before another loop iteration overwrites shared storage.
        __syncthreads();
    }
    /// Extra threads at an edge participate in barriers but must not write outside C.
    if (row < m && col < n)
        c[row * n + col] = sum;
}
void ok(cudaError_t status) {
    if (status != cudaSuccess)
        /// [7.02.12] cudaGetErrorString: Maps a CUDA runtime error to a textual description.
        throw std::runtime_error(cudaGetErrorString(status));
}
void ok(cublasStatus_t status) {
    if (status != CUBLAS_STATUS_SUCCESS)
        throw std::runtime_error("cuBLAS " + std::to_string(static_cast<int>(status)));
}
struct Device {
    float *data;
    explicit Device(std::size_t count) {
        void *raw{};
        /// [7.02.03] cudaMalloc: Allocates device storage of the requested byte size. The returned
        /// pointer is a device pointer.
        ok(cudaMalloc(&raw, count * sizeof(float)));
        data = static_cast<float *>(raw);
    }
    ~Device() {
        /// [7.02.04] cudaFree: Releases an owned CUDA allocation. Synchronization behavior depends on the
        /// allocation and API family.
        cudaFree(data);
    }
    Device(const Device &) = delete;
};
struct Pinned {
    float *data;
    explicit Pinned(std::size_t count) {
        void *raw{};
        ok(cudaMallocHost(&raw, count * sizeof(float)));
        data = static_cast<float *>(raw);
    }
    ~Pinned() {
        cudaFreeHost(data);
    }
    Pinned(const Pinned &) = delete;
};
struct Stream {
    cudaStream_t value{};
    Stream() {
        /// [7.02.06] cudaStreamCreate: Creates an explicit stream with ordered commands. Default-stream
        /// interaction depends on configuration.
        ok(cudaStreamCreate(&value));
    }
    ~Stream() {
        //# [7.02.07] cudaStreamSynchronize: Waits for prior work in the stream. It can surface
        //# asynchronous execution errors.
        cudaStreamSynchronize(value);
        /// [7.02.08] cudaStreamDestroy: Releases stream ownership. Pending work and lifetime follow the
        /// documented runtime rules.
        cudaStreamDestroy(value);
    }
    Stream(const Stream &) = delete;
};
struct Event {
    cudaEvent_t value{};
    Event() {
        ok(cudaEventCreate(&value));
    }
    ~Event() {
        cudaEventDestroy(value);
    }
    Event(const Event &) = delete;
};
struct Blas {
    cublasHandle_t handle{};
    Blas() {
        /// [7.02.14] cublasCreate: Creates cuBLAS context state for the current device. It can allocate
        /// internal resources.
        ok(cublasCreate(&handle));
    }
    ~Blas() {
        /// [7.02.17] cublasDestroy: Destroys cuBLAS context resources. This operation can synchronize.
        cublasDestroy(handle);
    }
    Blas(const Blas &) = delete;
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() try {
    int count{};
    /// [7.02.01] cudaGetDeviceCount: Reports usable CUDA devices visible to the process under its
    /// runtime environment.
    ok(cudaGetDeviceCount(&count));
    if (count == 0)
        return 2;
    /// [7.02.02] cudaSetDevice: Selects the current CUDA device for the calling host thread. The
    /// runtime can initialize device state.
    ok(cudaSetDevice(0));
    constexpr int m = 35, k = 17, n = 19;
    Pinned a(m * k), b(k * n), result(m * n);
    Device da(m * k), db(k * n), dc(m * n);
    Stream stream;
    Event begin, end;
    Blas blas;
    /// [7.02.15] cublasSetStream: Sets the stream used by subsequent operations on the handle. Stream
    /// changes also affect configured workspace as documented.
    ok(cublasSetStream(blas.handle, stream.value));
    for (int i = 0; i < m * k; ++i)
        a.data[i] = float(i % 11 - 5) / 8;
    for (int i = 0; i < k * n; ++i)
        b.data[i] = float(i % 7 - 3) / 8;
    /// [7.02.05] cudaMemcpyAsync: Queues a transfer on a stream. Page-locked host memory supports the
    /// intended asynchronous transfer behavior.
    ok(cudaMemcpyAsync(da.data, a.data, m * k * sizeof(float), cudaMemcpyHostToDevice,
                       stream.value));
    ok(cudaMemcpyAsync(db.data, b.data, k * n * sizeof(float), cudaMemcpyHostToDevice,
                       stream.value));
    /// [7.02.09] cudaEventRecord: Inserts a record operation into a stream for dependency or timing
    /// use.
    ok(cudaEventRecord(begin.value, stream.value));
    const dim3 blocks((n + tile - 1) / tile, (m + tile - 1) / tile);
    gemm_tiled_kernel<<<blocks, dim3(tile, tile), 0, stream.value>>>(da.data, db.data, dc.data, m,
                                                                     k, n);
    /// [7.02.11] cudaGetLastError: Reads and resets the CUDA runtime's last error for the calling
    /// host thread.
    ok(cudaGetLastError());
    ok(cudaEventRecord(end.value, stream.value));
    auto check = [&] {
        ok(cudaMemcpyAsync(result.data, dc.data, m * n * sizeof(float), cudaMemcpyDeviceToHost,
                           stream.value));
        ok(cudaStreamSynchronize(stream.value));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) {
                double expected = 0;
                for (int l = 0; l < k; ++l)
                    expected += double(a.data[i * k + l]) * b.data[l * n + j];
                const float got = result.data[i * n + j];
                if (!std::isfinite(got) || std::abs(got - expected) > 1e-5)
                    throw std::runtime_error("GEMM comparison failed");
            }
    };
    check();
    float ms{};
    /// [7.02.10] cudaEventElapsedTime: Computes elapsed milliseconds between completed timing events.
    /// Other queued activity can affect the interval.
    ok(cudaEventElapsedTime(&ms, begin.value, end.value));
    std::cout << "tiled kernel milliseconds " << ms << '\n';
    const float alpha = 1, beta = 0;
    /// [7.02.16] cublasSgemm: Queues single-precision GEMM using cuBLAS column-major interpretation.
    /// The row-major example computes C-transpose by reversing the operands.
    ok(cublasSgemm(blas.handle, CUBLAS_OP_N, CUBLAS_OP_N, n, m, k, &alpha, db.data, n, da.data, k,
                   &beta, dc.data, n));
    check();
    return 0;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
