//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.04] scaled_dot_product_attention — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: This is a small educational decoder trained on a deterministic fixture. It
/// demonstrates embeddings, positional rotation, causal attention, normalization, an MLP,
/// optimization, checkpointing and generation. Its scale does not establish real-world
/// language-model quality.
/// Expected result: All trainable weights participate in reverse-mode optimization. The trained
/// checkpoint lowers NLL and generates 2,3,0,1,2 after 0,1.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/transformer/main.cpp
/// Platform: Windows, Linux and macOS
/// Build target: guide_6_06_04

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
/// [6.06.01] TokenEmbedding: Gathers a trainable row from the token embedding matrix.
/// Backpropagated gradients reach the selected rows.
struct TokenEmbedding {
    static Vector at(const Vector &p, int token) {
        if (token < 0 || token >= static_cast<int>(vocab))
            throw std::out_of_range("token");
        const auto start = p.begin() + Layout::embedding + token * width;
        return Vector(start, start + width);
    }
};
/// [6.06.02] RoPE: Rotates pairs of query and key features by position-dependent angles. The
/// relative phase changes with token distance.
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
/// [6.06.03] RMSNorm: Divides features by the square root of their mean square plus epsilon and
/// applies a learned scale.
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
/// [6.06.06] KVCache: Stores per-position key and value vectors for one sequence. It avoids
/// recomputing earlier projections during incremental generation.
struct KVCache {
    std::vector<Vector> keys, values;
    void append(Vector key, Vector value) {
        if (keys.size() >= context || key.size() != width || value.size() != width)
            throw std::length_error("KV cache");
        /// std::move permits ownership transfer; the receiving operation performs the move.
        keys.push_back(std::move(key));
        /// std::move permits ownership transfer; the receiving operation performs the move.
        values.push_back(std::move(value));
    }
};
/// [6.06.05] causal_mask: Defines allowed attention edges with key≤query. It prevents future
/// target information leaking into training.
bool causal_mask(std::size_t query, std::size_t key) noexcept {
    return key <= query;
}
//# [6.06.04] scaled_dot_product_attention: Computes masked dot scores divided by sqrt(head
//# width), stable softmax and the weighted sum of values.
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
/// [6.06.07] SwiGLU: Computes SiLU(gate(x)) elementwise times up(x), then projects down. It
/// introduces multiplicative gating in the feed-forward block.
struct SwiGLU {
    static Vector apply(const Vector &x, const Vector &p) {
        auto gate = linear(x, p, Layout::gate, hidden);
        const auto up = linear(x, p, Layout::up, hidden);
        for (std::size_t i = 0; i < gate.size(); ++i)
            gate[i] = (gate[i] / (exp(gate[i] * -1.) + 1.)) * up[i];
        return linear(gate, p, Layout::down, width);
    }
};
/// [6.06.08] TransformerBlock: Applies pre-normalized attention and a gated feed-forward sublayer
/// with residual connections.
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
/// [6.06.09] DecoderOnlyLM: Maps tokens to logits with embeddings, a causal Transformer block,
/// final normalization and vocabulary projection.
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
/// [6.06.10] LrSchedule: Provides warmup followed by cosine decay for the tiny training run.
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
/// [6.06.11] generate: Prefills the prompt, selects tokens greedily and reuses the KV cache
/// during decoding.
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
/// [6.06.12] ModelCheckpoint: Saves and restores the tiny transformer's flat weights with a
/// format marker and shape count.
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
/// [6.06.13] TinyLlmEvaluation: Computes held-out mean next-token cross-entropy and perplexity
/// under the causal model.
struct TinyLlmEvaluation {
    double nll, perplexity;
    static TinyLlmEvaluation run(const DecoderOnlyLM &model, std::span<const int> tokens) {
        Tape tape;
        const double nll = loss(tape, model.parameters(tape), tokens).value();
        return {nll, std::exp(nll)};
    }
};
/// Entry point: zero means success; nonzero reports usage or a failed contract.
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
