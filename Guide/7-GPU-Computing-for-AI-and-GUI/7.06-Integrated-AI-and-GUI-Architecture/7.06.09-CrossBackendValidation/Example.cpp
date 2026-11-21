//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.06.09] CrossBackendValidation — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: This workflow is a CPU execution model of GPU ownership, budgets and fences. It
/// validates contracts before selecting a native backend. It does not measure GPU speed. A
/// submitted command retains its buffers until its completion future resolves.
/// Expected result: The reference checks a matrix result, queue pressure, upload-slot retirement,
/// stale resources and backend selection.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/gpu_core/main.cpp
/// Platform: Windows, Linux and macOS
/// Build target: guide_7_06_09

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <functional>
#include <future>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

/// [7.01.08] GemmShape: Defines M output rows, N output columns and K shared terms. It checks
/// products against allocation limits.
struct GemmShape {
    std::size_t m, k, n;
    static std::size_t count(std::size_t a, std::size_t b) {
        if (!a || !b || a > (1u << 22) / b)
            throw std::length_error("GEMM");
        return a * b;
    }
};
/// [7.01.05] matmul_reference: Computes a row-major matrix product with double accumulation for
/// comparison.
std::vector<float> matmul_reference(GemmShape s, std::span<const float> a,
                                    std::span<const float> b) {
    if (a.size() != GemmShape::count(s.m, s.k) || b.size() != GemmShape::count(s.k, s.n))
        throw std::invalid_argument("GEMM inputs");
    std::vector<float> c(GemmShape::count(s.m, s.n));
    /// Row-major C has M rows and N columns. K is the shared reduction dimension.
    for (std::size_t i = 0; i < s.m; ++i)
        for (std::size_t j = 0; j < s.n; ++j) {
            /// A wider accumulator makes this a useful correctness reference for float kernels.
            double sum = 0;
            for (std::size_t k = 0; k < s.k; ++k)
                /// A[i,k] and B[k,j] each use their own physical row width.
                sum += static_cast<double>(a[i * s.k + k]) * b[k * s.n + j];
            c[i * s.n + j] = static_cast<float>(sum);
        }
    return c;
}
/// [7.01.06] compare_tensors: Checks each pair against absolute plus relative error tolerance and
/// rejects nonfinite values.
bool compare_tensors(std::span<const float> a, std::span<const float> b, float absolute,
                     float relative) {
    if (a.size() != b.size() || !(absolute >= 0 && relative >= 0) || !std::isfinite(absolute) ||
        !std::isfinite(relative))
        return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (!std::isfinite(a[i]) || !std::isfinite(b[i]) ||
            std::abs(double(a[i]) - b[i]) > absolute + double(relative) * std::abs(b[i]))
            return false;
    return true;
}
/// [7.06.07] GpuProfiler: Distinguishes host wall time from device events. The portable fixture
/// records host duration only.
struct GpuProfiler {
    template <class F> static double host_ms(F &&f) {
        const auto t = std::chrono::steady_clock::now();
        std::forward<F>(f)();
        return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t)
            .count();
    }
};
/// [7.01.07] GemmBenchmark: Separates correctness from timing and records a warmup and measured
/// CPU pass in the fixture.
struct GemmBenchmark {
    static double run(GemmShape shape, std::span<const float> a, std::span<const float> b) {
        const auto expected = matmul_reference(shape, a, b);
        const auto ms = GpuProfiler::host_ms([&] {
            if (!compare_tensors(matmul_reference(shape, a, b), expected, 0, 0))
                throw std::runtime_error("reference");
        });
        return ms;
    }
};
/// [7.01.11] DeviceBudget: Checks requested byte counts against an application budget. Real
/// deployments also query the device and driver budget.
struct DeviceBudget {
    std::size_t cap, used{};
    bool claim(std::size_t bytes) {
        if (bytes > cap - used)
            return false;
        used += bytes;
        return true;
    }
};
/// [7.01.02] GpuBuffer: Represents owned storage. The fixture uses shared ownership so recorded
/// work pins the buffer until completion.
struct GpuBuffer {
    std::shared_ptr<std::vector<float>> storage;
    unsigned generation;
};
/// [7.01.04] GpuFence: Wraps a completion state. Waiting makes host consumption legal when the
/// backend also supplies the required memory visibility.
struct GpuFence {
    std::shared_future<void> complete;
    bool ready() const {
        return complete.wait_for(std::chrono::seconds(0)) == std::future_status::ready;
    }
    void wait() const {
        complete.get();
    }
};
/// [7.01.03] CommandEncoder: Records operations and their captured resources before submission.
/// Native implementations record backend commands instead of CPU callables.
struct CommandEncoder {
    std::vector<std::function<void()>> commands;
    CommandEncoder() = default;
    CommandEncoder(const CommandEncoder &) = delete;
    CommandEncoder(CommandEncoder &&) = default;
};
/// [7.01.01] GpuDevice: Owns a command submission domain and produces buffers and completion
/// fences. The example uses a CPU executor to test ownership without graphics hardware.
class GpuDevice {
    unsigned generation_;

  public:
    explicit GpuDevice(unsigned generation) : generation_(generation) {}
    GpuBuffer allocate(std::size_t count) const {
        if (!count || count > (1u << 22))
            throw std::length_error("buffer");
        return {std::make_shared<std::vector<float>>(count), generation_};
    }
    GpuFence submit(CommandEncoder &&batch) const {
        /// std::move permits ownership transfer; the receiving operation performs the move.
        auto commands = std::move(batch.commands);
        batch.commands.clear();
        if (commands.empty())
            throw std::invalid_argument("empty command buffer");
        return {std::async(std::launch::async, [commands = std::move(commands)]() mutable {
                    for (auto &command : commands)
                        command();
                }).share()};
    }
};
/// [7.01.09] UploadRing: Tracks staging slots whose reuse is gated by prior completion. The ring
/// avoids rewriting memory while a consumer still reads it.
class UploadRing {
    std::vector<std::optional<GpuFence>> slots_;

  public:
    explicit UploadRing(std::size_t slots) : slots_(slots) {}
    std::optional<std::size_t> acquire() {
        for (std::size_t i = 0; i < slots_.size(); ++i) {
            auto &fence = slots_[i];
            if (!fence)
                return i; // Single producer: submit before the next acquire.
            if (fence->ready()) {
                fence->wait();
                fence.reset();
                return i;
            }
        }
        return {};
    }
    void submitted(std::size_t i, GpuFence fence) {
        /// std::move permits ownership transfer; the receiving operation performs the move.
        slots_.at(i) = std::move(fence);
    }
};
/// [7.01.10] FramesInFlight: Bounds submitted but unretired frames. Latency and allocation
/// pressure increase with more queued work.
class FramesInFlight {
    std::size_t limit_;
    std::vector<GpuFence> frames_;

  public:
    explicit FramesInFlight(std::size_t limit) : limit_(limit) {}
    bool admit(GpuFence fence) {
        std::erase_if(frames_, [](const auto &frame) {
            if (!frame.ready())
                return false;
            frame.wait();
            return true;
        });
        if (frames_.size() >= limit_)
            return false;
        /// std::move permits ownership transfer; the receiving operation performs the move.
        frames_.push_back(std::move(fence));
        return true;
    }
};
/// [7.06.03] PresentationFence: Records separate GPU and presentation retirement evidence in the
/// portable design. Native APIs have different swapchain lifetime mechanisms.
struct PresentationFence {
    GpuFence gpu;
    bool retired{};
    bool reusable() const {
        return retired && gpu.ready();
    }
};
/// [7.06.01] GpuTensorInterop: Carries an owned compute resource and the dependency that makes
/// its data consumable. The native SDL example binds one buffer across compute and graphics
/// passes.
struct GpuTensorInterop {
    GpuBuffer buffer;
    GpuFence fence;
    std::span<const float> consume(unsigned generation) const {
        if (generation != buffer.generation)
            throw std::invalid_argument("stale resource");
        fence.wait();
        return *buffer.storage;
    }
};
/// [7.06.02] FrameGraph: Schedules upload, compute and graphics consumption in dependency order.
/// The example tests sequence ordering and resource ownership.
struct FrameGraph {
    static CommandEncoder encode(GpuBuffer resource, GemmShape shape, std::vector<float> a,
                                 std::vector<float> b, std::shared_future<void> input_ready) {
        CommandEncoder batch;
        batch.commands.push_back([input_ready] { input_ready.get(); });
        /// std::move permits ownership transfer; the receiving operation performs the move.
        batch.commands.push_back([resource, shape, a = std::move(a), b = std::move(b)] {
            const auto result = matmul_reference(shape, a, b);
            std::ranges::copy(result, resource.storage->begin());
        });
        batch.commands.push_back([resource] {
            if (resource.storage->empty())
                throw std::runtime_error("render input");
        });
        return batch;
    }
};
/// [7.06.04] BackendCapabilities: Describes the result of probing required compute and GUI
/// features. The advertised list is platform-dependent.
struct BackendCapabilities {
    std::string_view name;
    bool gemm, present;
};
/// [7.06.06] CpuFallbackPolicy: Chooses the CPU reference path when a suitable accelerator is
/// absent. It preserves functional behavior under a smaller workload budget.
struct CpuFallbackPolicy {
    static BackendCapabilities choose(std::size_t work) {
        if (work > (1u << 20))
            throw std::length_error("CPU fallback workload");
        return {"cpu", true, false};
    }
};
/// [7.06.05] BackendSelector: Chooses a compatible backend in a deterministic preference order.
struct BackendSelector {
    static BackendCapabilities choose(std::span<const BackendCapabilities> candidates, bool present,
                                      std::size_t work) {
        for (auto item : candidates)
            if (item.gemm && (!present || item.present))
                return item;
        return CpuFallbackPolicy::choose(work);
    }
};
/// [7.06.08] DeviceLossRecovery: Advances a generation counter when device state is lost so stale
/// frame resources can be rejected.
struct DeviceLossRecovery {
    unsigned generation = 1;
    void invalidate() {
        if (generation == ~0u)
            throw std::overflow_error("device generation");
        ++generation;
    }
};
//# [7.06.09] CrossBackendValidation: Compares backend results against the CPU reference using a
//# numerical error contract. It tests invalid sizes and lifecycle transitions separately.
struct CrossBackendValidation {
    static bool run() {
        constexpr GemmShape s{1, 2, 1};
        const std::vector<float> a{2, 3}, b{4, 5};
        DeviceBudget budget{64};
        if (!budget.claim(4) || budget.claim(65) || GemmBenchmark::run(s, a, b) < 0)
            return false;
        DeviceLossRecovery recovery;
        GpuDevice device(recovery.generation);
        auto buffer = device.allocate(1);
        UploadRing ring(1);
        FramesInFlight frames(1);
        std::promise<void> input;
        const auto slot = ring.acquire();
        auto fence = device.submit(FrameGraph::encode(buffer, s, a, b, input.get_future().share()));
        ring.submitted(slot.value(), fence);
        const bool queued = frames.admit(fence) && !ring.acquire();
        input.set_value();
        GpuTensorInterop interop{buffer, fence};
        PresentationFence present{fence, false};
        const auto data = interop.consume(recovery.generation);
        if (!queued || !compare_tensors(data, std::array{23.f}, 1e-6f, 1e-6f) ||
            present.reusable() || !ring.acquire())
            return false;
        present.retired = true;
        recovery.invalidate();
        try {
            (void)interop.consume(recovery.generation);
            return false;
        } catch (const std::invalid_argument &) {
        }
        constexpr std::array candidates{BackendCapabilities{"no device", false, false}};
        return present.reusable() && BackendSelector::choose(candidates, true, 8).name == "cpu";
    }
};
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    return CrossBackendValidation::run() ? 0 : 1;
}
