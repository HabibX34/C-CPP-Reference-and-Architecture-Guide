//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Train and decode a tiny Transformer from scratch
//! ============================================================================
/// Target  Windows, Linux and macOS
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// All trainable weights participate in reverse-mode optimization. The trained checkpoint lowers
/// NLL and generates 2,3,0,1,2 after 0,1.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include "checkpoint.hpp"
#include "optim.hpp"
#include "tape.hpp"
#include <array>
#include <iostream>
#include <numbers>
#include <random>

using Vector = std::vector<Variable>;
constexpr std::size_t width = 4, vocab = 4, hidden = 8, context = 32;
struct Layout {
    static constexpr std::size_t embedding = 0, norm1 = vocab * width, q = norm1 + width;
    static constexpr std::size_t k = q + width * width, v = k + width * width,
                                 o = v + width * width;
    static constexpr std::size_t norm2 = o + width * width, gate = norm2 + width;
    static constexpr std::size_t up = gate + hidden * width, down = up + hidden * width;
    static constexpr std::size_t norm3 = down + width * hidden, logits = norm3 + width;
    static constexpr std::size_t size = logits + vocab * width;
};
Vector linear(const Vector &x, const Vector &weights, std::size_t offset, std::size_t rows) {
    Vector y;
    for (std::size_t r = 0; r < rows; ++r) {
        auto result = x.front().tape->scalar(0.);
        for (std::size_t c = 0; c < x.size(); ++c)
            result = result + x[c] * weights.at(offset + r * x.size() + c);
        y.push_back(result);
    }
    return y;
}
Vector residual(Vector a, const Vector &b) {
    for (std::size_t i = 0; i < a.size(); ++i)
        a[i] = a[i] + b.at(i);
    return a;
}
struct TokenEmbedding {
    static Vector at(const Vector &p, int token) {
        if (token < 0 || token >= static_cast<int>(vocab))
            throw std::out_of_range("token");
        const auto start = p.begin() + Layout::embedding + token * width;
        return Vector(start, start + width);
    }
};
struct RoPE {
    static Vector rotate(Vector x, std::size_t pos) {
        for (std::size_t i = 0; i < x.size(); i += 2) {
            const auto a = x[i], b = x[i + 1];
            const double angle = pos / std::pow(10000., static_cast<double>(i) / x.size());
            const double c = std::cos(angle), s = std::sin(angle);
            x[i] = a * c - b * s;
            x[i + 1] = a * s + b * c;
        }
        return x;
    }
};
struct RMSNorm {
    static Vector apply(Vector x, const Vector &weights, std::size_t offset) {
        auto mean = x.front().tape->scalar(0.);
        for (auto a : x)
            mean = mean + a * a;
        const auto rms = sqrt(mean / static_cast<double>(x.size()) + 1e-5);
        for (std::size_t i = 0; i < x.size(); ++i)
            x[i] = x[i] * weights[offset + i] / rms;
        return x;
    }
};
struct KVCache {
    std::vector<Vector> keys, values;
    void append(Vector key, Vector value) {
        if (keys.size() >= context || key.size() != width || value.size() != width)
            throw std::length_error("KV cache");
        keys.push_back(std::move(key));
        values.push_back(std::move(value));
    }
};
bool causal_mask(std::size_t query, std::size_t key) noexcept {
    return key <= query;
}
Vector scaled_dot_product_attention(const Vector &q, const KVCache &kv,
                                    std::size_t query_position) {
    if (q.size() != width || kv.keys.empty() || kv.keys.size() != kv.values.size())
        throw std::invalid_argument("attention shape");
    auto &tape = *q.front().tape;
    Vector scores;
    for (std::size_t i = 0; i < kv.keys.size() && causal_mask(query_position, i); ++i) {
        auto dot = tape.scalar(0.);
        for (std::size_t j = 0; j < width; ++j)
            dot = dot + q[j] * kv.keys[i][j];
        scores.push_back(dot / std::sqrt(static_cast<double>(width)));
    }
    double peak = scores.front().value();
    for (auto s : scores)
        peak = std::max(peak, s.value());
    auto total = tape.scalar(0.);
    for (auto &s : scores) {
        s = exp(s - peak);
        total = total + s;
    }
    Vector result(width, tape.scalar(0.));
    for (std::size_t i = 0; i < scores.size(); ++i)
        for (std::size_t j = 0; j < width; ++j)
            result[j] = result[j] + (scores[i] / total) * kv.values[i][j];
    return result;
}
struct SwiGLU {
    static Vector apply(const Vector &x, const Vector &p) {
        auto gate = linear(x, p, Layout::gate, hidden);
        const auto up = linear(x, p, Layout::up, hidden);
        for (std::size_t i = 0; i < gate.size(); ++i)
            gate[i] = (gate[i] / (exp(gate[i] * -1.) + 1.)) * up[i];
        return linear(gate, p, Layout::down, width);
    }
};
struct TransformerBlock {
    static Vector forward(Vector x, const Vector &p, KVCache &cache) {
        const auto position = cache.keys.size();
        const auto n = RMSNorm::apply(x, p, Layout::norm1);
        const auto q = RoPE::rotate(linear(n, p, Layout::q, width), position);
        cache.append(RoPE::rotate(linear(n, p, Layout::k, width), position),
                     linear(n, p, Layout::v, width));
        x = residual(x,
                     linear(scaled_dot_product_attention(q, cache, position), p, Layout::o, width));
        return residual(x, SwiGLU::apply(RMSNorm::apply(x, p, Layout::norm2), p));
    }
};
struct DecoderOnlyLM {
    std::vector<double> weights;
    DecoderOnlyLM() : weights(Layout::size) {
        std::mt19937 rng(81);
        std::uniform_real_distribution<double> init(-.3, .3);
        for (auto &w : weights)
            w = init(rng);
        for (auto offset : {Layout::norm1, Layout::norm2, Layout::norm3})
            std::fill_n(weights.begin() + offset, width, 1.);
    }
    Vector parameters(Tape &tape) const {
        Vector p;
        for (double value : weights)
            p.push_back(tape.scalar(value));
        return p;
    }
    static Vector step(int token, const Vector &p, KVCache &cache) {
        auto h = TransformerBlock::forward(TokenEmbedding::at(p, token), p, cache);
        return linear(RMSNorm::apply(h, p, Layout::norm3), p, Layout::logits, vocab);
    }
};
Variable loss(Tape &tape, const Vector &p, std::span<const int> tokens) {
    if (tokens.size() < 2 || tokens.size() > context)
        throw std::invalid_argument("sequence");
    KVCache kv;
    auto total = tape.scalar(0.);
    for (std::size_t i = 0; i + 1 < tokens.size(); ++i) {
        const auto logits = DecoderOnlyLM::step(tokens[i], p, kv);
        const auto chosen = logits.at(static_cast<std::size_t>(tokens[i + 1]));
        double peak = logits.front().value();
        for (auto x : logits)
            peak = std::max(peak, x.value());
        auto sum = tape.scalar(0.);
        for (auto x : logits)
            sum = sum + exp(x - peak);
        total = total + log(sum) + peak - chosen;
    }
    return total / static_cast<double>(tokens.size() - 1);
}
struct LrSchedule {
    unsigned warmup, steps;
    double base;
    double at(unsigned step) const {
        if (!warmup || warmup >= steps || step >= steps || !(base > 0))
            throw std::invalid_argument("schedule");
        if (step < warmup)
            return base * (step + 1) / warmup;
        const double progress = static_cast<double>(step - warmup) / (steps - warmup);
        return base * (.1 + .45 * (1 + std::cos(std::numbers::pi * progress)));
    }
};
std::vector<int> generate(const DecoderOnlyLM &model, std::span<const int> prompt,
                          std::size_t count) {
    if (prompt.empty() || prompt.size() > context || count > context - prompt.size())
        throw std::invalid_argument("generation budget");
    Tape tape;
    const auto p = model.parameters(tape);
    KVCache cache;
    Vector logits;
    for (int token : prompt)
        logits = DecoderOnlyLM::step(token, p, cache);
    std::vector<int> generated;
    for (std::size_t i = 0; i < count; ++i) {
        const int token = static_cast<int>(
            std::max_element(logits.begin(), logits.end(),
                             [](Variable a, Variable b) { return a.value() < b.value(); }) -
            logits.begin());
        generated.push_back(token);
        if (i + 1 < count)
            logits = DecoderOnlyLM::step(token, p, cache);
    }
    return generated;
}
struct ModelCheckpoint {
    static void save(const std::filesystem::path &path, const DecoderOnlyLM &model) {
        Checkpoint::save(path, model.weights, "CCREF_TRANSFORMER_1");
    }
    static DecoderOnlyLM load(const std::filesystem::path &path) {
        DecoderOnlyLM model;
        model.weights = Checkpoint::load(path, Layout::size, "CCREF_TRANSFORMER_1");
        return model;
    }
};
struct TinyLlmEvaluation {
    double nll, perplexity;
    static TinyLlmEvaluation run(const DecoderOnlyLM &model, std::span<const int> tokens) {
        Tape tape;
        const double nll = loss(tape, model.parameters(tape), tokens).value();
        return {nll, std::exp(nll)};
    }
};
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    constexpr std::array train{0, 1, 2, 3, 0, 1, 2, 3, 0};
    constexpr std::array holdout{2, 3, 0, 1, 2, 3, 0, 1};
    DecoderOnlyLM model;
    const auto initial = TinyLlmEvaluation::run(model, holdout);
    const LrSchedule schedule{8, 150, .025};
    AdamState state(Layout::size);
    for (unsigned step = 0; step < schedule.steps; ++step) {
        Tape tape;
        const auto p = model.parameters(tape);
        tape.backward(loss(tape, p, train));
        std::vector<double> grad;
        for (auto x : p)
            grad.push_back(x.grad());
        clip_grad_norm(grad, 1.);
        adamw_step(model.weights, grad, state, schedule.at(step), .001);
    }
    ModelCheckpoint::save(argv[1], model);
    const auto restored = ModelCheckpoint::load(argv[1]);
    const auto final = TinyLlmEvaluation::run(restored, holdout);
    std::cout << "held-out perplexity " << initial.perplexity << " -> " << final.perplexity << '\n';
    return restored.weights == model.weights && final.nll < .3 * initial.nll &&
                   generate(restored, std::array{0, 1}, 5) == std::vector<int>{2, 3, 0, 1, 2}
               ? 0
               : 1;
}
