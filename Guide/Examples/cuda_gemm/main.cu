//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! CUDA tiled GEMM and cuBLAS comparison
//! ============================================================================
/// Target  Windows or Linux · NVIDIA GPU and compatible CUDA toolkit
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The non-tile-aligned product matches the CPU for both GPU paths. The printed time covers the
/// tiled kernel interval.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include <cmath>
#include <cublas_v2.h>
#include <cuda_runtime.h>
#include <iostream>
#include <stdexcept>
#include <string>

constexpr int tile = 16;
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
        ok(cudaMalloc(&raw, count * sizeof(float)));
        data = static_cast<float *>(raw);
    }
    ~Device() {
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
        ok(cudaStreamCreate(&value));
    }
    ~Stream() {
        cudaStreamSynchronize(value);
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
        ok(cublasCreate(&handle));
    }
    ~Blas() {
        cublasDestroy(handle);
    }
    Blas(const Blas &) = delete;
};

int main() try {
    int count{};
    ok(cudaGetDeviceCount(&count));
    if (count == 0)
        return 2;
    ok(cudaSetDevice(0));
    constexpr int m = 35, k = 17, n = 19;
    Pinned a(m * k), b(k * n), result(m * n);
    Device da(m * k), db(k * n), dc(m * n);
    Stream stream;
    Event begin, end;
    Blas blas;
    ok(cublasSetStream(blas.handle, stream.value));
    for (int i = 0; i < m * k; ++i)
        a.data[i] = float(i % 11 - 5) / 8;
    for (int i = 0; i < k * n; ++i)
        b.data[i] = float(i % 7 - 3) / 8;
    ok(cudaMemcpyAsync(da.data, a.data, m * k * sizeof(float), cudaMemcpyHostToDevice,
                       stream.value));
    ok(cudaMemcpyAsync(db.data, b.data, k * n * sizeof(float), cudaMemcpyHostToDevice,
                       stream.value));
    ok(cudaEventRecord(begin.value, stream.value));
    const dim3 blocks((n + tile - 1) / tile, (m + tile - 1) / tile);
    gemm_tiled_kernel<<<blocks, dim3(tile, tile), 0, stream.value>>>(da.data, db.data, dc.data, m,
                                                                     k, n);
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
    ok(cudaEventElapsedTime(&ms, begin.value, end.value));
    std::cout << "tiled kernel milliseconds " << ms << '\n';
    const float alpha = 1, beta = 0;
    ok(cublasSgemm(blas.handle, CUBLAS_OP_N, CUBLAS_OP_N, n, m, k, &alpha, db.data, n, da.data, k,
                   &beta, dc.data, n));
    check();
    return 0;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
