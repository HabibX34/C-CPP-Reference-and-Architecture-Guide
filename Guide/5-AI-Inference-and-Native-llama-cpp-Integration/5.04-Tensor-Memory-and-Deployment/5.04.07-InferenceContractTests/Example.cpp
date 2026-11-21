//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.04.07] InferenceContractTests — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Check shape products before allocation. TensorView borrows bytes; TensorBuffer owns
/// storage. A device lease pins its owner until completion. The manifest validators demonstrate
/// metadata validation rather than cryptographic file verification.
/// Expected result: The fixture checks shapes, bytes, buffer lifetime, manifests and a queue at
/// capacity.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/tensor_infer/main.cpp
/// Platform: Windows, Linux and macOS
/// Build target: guide_5_04_07

#include <algorithm>
#include <cstddef>
#include <deque>
#include <future>
#include <limits>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

/// [5.04.04] DType: Separates element interpretation from buffer byte size. An adapter maps it to
/// the runtime's exact element type.
enum class DType { f32, u8 };
/// [5.04.01] TensorShape: Stores extents and computes an overflow-checked element count. Runtime
/// dimensions are validated before allocation.
struct TensorShape {
    std::vector<std::size_t> extents;
    std::size_t count() const {
        if (extents.empty() || extents.size() > 8)
            throw std::invalid_argument("rank");
        std::size_t n = 1;
        for (auto d : extents) {
            if (!d || d > (1u << 22) || n > std::numeric_limits<std::size_t>::max() / d)
                throw std::length_error("shape");
            n *= d;
        }
        return n;
    }
};
/// [5.04.02] TensorView: Borrows byte storage together with shape and dtype. The owning buffer
/// and its backing allocation must outlive use.
struct TensorView {
    const TensorShape &shape;
    DType dtype;
    std::span<const std::byte> bytes;
};
/// [5.04.05] TensorValidator: Compares expected element count, type width and exact contiguous
/// byte length.
struct TensorValidator {
    static std::size_t bytes(const TensorShape &shape, DType dtype) {
        const std::size_t width = dtype == DType::f32 ? sizeof(float) : 1;
        const auto n = shape.count();
        if (n > (16 * 1024 * 1024) / width)
            throw std::length_error("tensor budget");
        return n * width;
    }
    static void check(TensorView view) {
        if (bytes(view.shape, view.dtype) != view.bytes.size())
            throw std::invalid_argument("storage length");
    }
};
/// [5.04.03] TensorBuffer: Owns a CPU tensor backing store and shape metadata. It can return
/// views and keeps typed alignment through a vector of floats.
struct TensorBuffer {
    TensorShape shape;
    std::vector<float> values;
    explicit TensorBuffer(TensorShape s)
        /// std::move permits ownership transfer; the receiving operation performs the move.
        : shape(std::move(s)), values(TensorValidator::bytes(shape, DType::f32) / sizeof(float)) {}
    TensorView view() const {
        return {shape, DType::f32, std::as_bytes(std::span(values))};
    }
};
/// [5.04.06] DeviceTensorLease: Keeps a backing owner pinned through an asynchronous completion
/// future. The example uses a CPU future as a completion adapter.
class DeviceTensorLease {
  public:
    DeviceTensorLease(std::shared_ptr<const TensorBuffer> owner, std::shared_future<void> done)
        /// std::move permits ownership transfer; the receiving operation performs the move.
        : owner_(std::move(owner)), done_(std::move(done)) {
        if (!owner_ || !done_.valid())
            throw std::invalid_argument("lease");
    }
    DeviceTensorLease(const DeviceTensorLease &) = delete;
    ~DeviceTensorLease() {
        done_.wait();
    }

  private:
    std::shared_ptr<const TensorBuffer> owner_;
    std::shared_future<void> done_;
};
bool digest(const std::string &s) {
    return s.size() == 64 && std::all_of(s.begin(), s.end(), [](char c) {
               return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
           });
}
/// [5.04.08] GGUF Model Manifest: Records the model hash, tokenizer/chat expectations and context
/// budget needed by llama.cpp deployment.
struct GgufModelManifest {
    std::string sha256, tokenizer, chat_template;
    unsigned context;
    bool valid() const {
        return digest(sha256) && !tokenizer.empty() && !chat_template.empty() && context >= 256 &&
               context <= 131072;
    }
};
/// [5.04.09] ONNX Model Manifest: Records the model digest, input name/shape and dtype contract
/// for the deployment.
struct OnnxModelManifest {
    std::string sha256, input;
    TensorShape shape;
    DType dtype;
    bool valid() const {
        if (!digest(sha256) || input.empty())
            return false;
        try {
            (void)TensorValidator::bytes(shape, dtype);
            return true;
        /// Stack unwinding releases RAII owners before this error reaches the console.
        } catch (const std::exception &) {
            return false;
        }
    }
};
/// [5.04.10] InferenceBackpressure: Bounds admitted work using a fixed-capacity queue. The
/// example implements a single-threaded core that a worker adapter can protect.
class InferenceBackpressure {
  public:
    explicit InferenceBackpressure(std::size_t count) : limit_(count) {}
    bool enqueue(std::string request) {
        if (queue_.size() == limit_ || request.size() > 32768)
            return false;
        /// std::move permits ownership transfer; the receiving operation performs the move.
        queue_.push_back(std::move(request));
        return true;
    }
    std::optional<std::string> pop() {
        if (queue_.empty())
            return {};
        /// std::move permits ownership transfer; the receiving operation performs the move.
        auto value = std::move(queue_.front());
        queue_.pop_front();
        return value;
    }

  private:
    std::size_t limit_;
    std::deque<std::string> queue_;
};
//# [5.04.07] InferenceContractTests: Exercises shape overflow, byte mismatch, owner lifetime and
//# queue backpressure.
struct InferenceContractTests {
    static bool run() {
        auto owner = std::make_shared<TensorBuffer>(TensorShape{{1, 4}});
        TensorValidator::check(owner->view());
        try {
            TensorValidator::check({owner->shape, DType::f32, {}});
            return false;
        } catch (const std::invalid_argument &) {
        }
        try {
            (void)TensorShape{{1u << 22, 1u << 22, 1u << 22, 1u << 22}}.count();
            return false;
        } catch (const std::length_error &) {
        }
        std::weak_ptr<TensorBuffer> observer = owner;
        {
            std::promise<void> signal;
            DeviceTensorLease lease(owner, signal.get_future().share());
            owner.reset();
            const bool pinned = !observer.expired();
            signal.set_value();
            if (!pinned)
                return false;
        }
        InferenceBackpressure queue(1);
        const std::string sample_digest(64, '0');
        return observer.expired() && queue.enqueue("a") && !queue.enqueue("b") &&
               queue.pop() == "a" && !queue.pop() &&
               GgufModelManifest{sample_digest, "bpe", "chat", 1024}.valid() &&
               OnnxModelManifest{sample_digest, "x", {{1, 4}}, DType::f32}.valid();
    }
};
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    return InferenceContractTests::run() ? 0 : 1;
}
