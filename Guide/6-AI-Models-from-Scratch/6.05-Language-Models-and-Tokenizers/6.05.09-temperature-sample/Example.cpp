//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.05.09] temperature_sample — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Split documents before building counts or vocabulary to avoid evaluation leakage.
/// BPE token IDs and merges must be saved together. Bound sampling temperature and probability
/// mass; a next-token model is trained on shifted targets.
/// Expected result: The tokenizer round-trips bytes, a held-out NLL is finite, and restricted
/// samplers choose the expected token.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/language/main.cpp
/// Platform: Windows, Linux and macOS
/// Build target: guide_6_05_09

#include "math.hpp"
#include <array>
#include <map>
#include <random>
#include <string>
#include <string_view>
#include <utility>

using Pair = std::pair<int, int>;
std::vector<int> base_ids(std::string_view text) {
    std::vector<int> ids;
    for (unsigned char byte : text)
        ids.push_back(byte);
    return ids;
}
void merge(std::vector<int> &ids, Pair pair, int token) {
    std::vector<int> next;
    next.reserve(ids.size());
    for (std::size_t i = 0; i < ids.size(); ++i) {
        if (i + 1 < ids.size() && Pair{ids[i], ids[i + 1]} == pair) {
            next.push_back(token);
            ++i;
        } else
            next.push_back(ids[i]);
    }
    ids.swap(next);
}
/// [6.05.05] BpeTokenizer: Owns merge order and token byte spellings. The base vocabulary
/// contains all byte values.
class BpeTokenizer {
    /// [6.05.04] BpeTrainer: Repeatedly merges a frequent adjacent pair over a byte corpus using
    /// deterministic tie breaking.
    friend struct BpeTrainer;
    std::vector<Pair> merges_;
    std::vector<std::string> spelling_;

  public:
    BpeTokenizer() {
        for (int i = 0; i < 256; ++i)
            spelling_.push_back(std::string(1, static_cast<char>(i)));
    }
    std::size_t size() const {
        return spelling_.size();
    }
    /// [6.05.06] encode: Maps bytes to base IDs and applies learned merges in rank order.
    std::vector<int> encode(std::string_view text) const {
        if (text.size() > (1u << 20))
            throw std::length_error("tokenizer input");
        auto ids = base_ids(text);
        for (std::size_t rank = 0; rank < merges_.size(); ++rank)
            merge(ids, merges_[rank], static_cast<int>(256 + rank));
        return ids;
    }
    /// [6.05.07] decode: Concatenates byte spellings for token IDs. Output is a byte string.
    std::string decode(std::span<const int> tokens) const {
        std::string out;
        for (int id : tokens) {
            if (id < 0 || static_cast<std::size_t>(id) >= size())
                throw std::out_of_range("token");
            const auto &piece = spelling_[id];
            if (piece.size() > (1u << 20) - out.size())
                throw std::length_error("decoded text");
            out += piece;
        }
        return out;
    }
};
struct BpeTrainer {
    static BpeTokenizer fit(std::string_view corpus, std::size_t steps) {
        if (corpus.size() > (1u << 20) || steps > 128)
            throw std::length_error("BPE budget");
        auto ids = base_ids(corpus);
        BpeTokenizer result;
        for (std::size_t round = 0; round < steps; ++round) {
            std::map<Pair, std::size_t> frequencies;
            for (std::size_t i = 1; i < ids.size(); ++i)
                ++frequencies[{ids[i - 1], ids[i]}];
            Pair best{};
            std::size_t count = 1;
            for (const auto &[pair, n] : frequencies)
                if (n > count) {
                    best = pair;
                    count = n;
                }
            if (count == 1)
                break;
            const int id = static_cast<int>(result.size());
            result.spelling_.push_back(result.spelling_[best.first] +
                                       result.spelling_[best.second]);
            result.merges_.push_back(best);
            merge(ids, best, id);
        }
        return result;
    }
};
/// [6.05.01] CorpusSplit: Separates training and evaluation documents before token statistics are
/// fitted.
struct CorpusSplit {
    std::string train, eval;
};
/// [6.05.02] NGramLM: Counts adjacent token pairs and uses add-one smoothing to produce a
/// conditional distribution.
class NGramLM {
    std::size_t vocab_;
    std::vector<std::size_t> pair_, total_;
    std::size_t index(int n) const {
        if (n < 0 || static_cast<std::size_t>(n) >= vocab_)
            throw std::out_of_range("token");
        return static_cast<std::size_t>(n);
    }

  public:
    explicit NGramLM(std::size_t size) : vocab_(size) {
        if (!size || size > 1024)
            throw std::length_error("bigram vocabulary");
        pair_.resize(size * size);
        total_.resize(size);
    }
    void train(std::span<const int> sequence) {
        for (std::size_t i = 1; i < sequence.size(); ++i) {
            const auto a = index(sequence[i - 1]), b = index(sequence[i]);
            ++pair_[a * vocab_ + b];
            ++total_[a];
        }
    }
    double probability(int first, int next) const {
        const auto a = index(first), b = index(next);
        return (1. + pair_[a * vocab_ + b]) / (static_cast<double>(vocab_) + total_[a]);
    }
};
/// [6.05.03] perplexity: Exponentiates mean next-token negative log-likelihood. Tokenization
/// affects the scale.
double perplexity(const NGramLM &lm, std::span<const int> tokens) {
    if (tokens.size() < 2)
        throw std::invalid_argument("evaluation length");
    double nll = 0;
    for (std::size_t i = 1; i < tokens.size(); ++i)
        nll -= std::log(lm.probability(tokens[i - 1], tokens[i]));
    return std::exp(nll / (tokens.size() - 1));
}
/// [6.05.08] CausalBatch: Forms aligned input and one-position-shifted next-token targets from a
/// sequence.
struct CausalBatch {
    std::vector<int> inputs, targets;
    explicit CausalBatch(std::span<const int> ids) {
        if (ids.size() < 2)
            throw std::invalid_argument("sequence length");
        inputs.assign(ids.begin(), ids.end() - 1);
        targets.assign(ids.begin() + 1, ids.end());
    }
};
//# [6.05.09] temperature_sample: Samples from the exponential distribution after temperature
//# scaling.
int temperature_sample(std::span<const double> logits, double temperature, std::mt19937 &rng) {
    if (!(temperature > 0 && std::isfinite(temperature)))
        throw std::invalid_argument("temperature");
    const auto m = maximum(logits);
    std::vector<double> p;
    for (auto n : logits)
        p.push_back(std::exp((n - m) / temperature));
    return std::discrete_distribution<int>(p.begin(), p.end())(rng);
}
std::vector<int> order(std::span<const double> logits) {
    (void)maximum(logits);
    if (logits.size() > 65536)
        throw std::length_error("sampling vocabulary");
    std::vector<int> ids(logits.size());
    std::iota(ids.begin(), ids.end(), 0);
    std::stable_sort(ids.begin(), ids.end(), [&](int a, int b) { return logits[a] > logits[b]; });
    return ids;
}
/// [6.05.10] top_k_sample: Selects the k highest-logit candidates and samples from their
/// renormalized weights.
int top_k_sample(std::span<const double> logits, std::size_t k, std::mt19937 &rng) {
    auto ids = order(logits);
    if (!k || k > ids.size())
        throw std::invalid_argument("k");
    std::vector<double> selected;
    for (std::size_t i = 0; i < k; ++i)
        selected.push_back(logits[ids[i]]);
    return ids[temperature_sample(selected, 1., rng)];
}
/// [6.05.11] top_p_sample: Sorts by probability and retains the smallest ranked prefix meeting
/// cumulative probability p, then samples from it.
int top_p_sample(std::span<const double> logits, double p, std::mt19937 &rng) {
    if (!(p > 0 && p <= 1))
        throw std::invalid_argument("p");
    auto ids = order(logits);
    const auto probabilities = softmax(logits);
    std::vector<double> kept;
    double total = 0;
    for (int id : ids) {
        kept.push_back(probabilities[id]);
        total += probabilities[id];
        if (total >= p)
            break;
    }
    double u = std::uniform_real_distribution<double>(0., total)(rng);
    for (std::size_t i = 0; i < kept.size(); ++i) {
        u -= kept[i];
        if (u < 0)
            return ids[i];
    }
    return ids[kept.size() - 1];
}
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const CorpusSplit corpus{"red blue red blue red blue", "red blue red"};
    const auto tok = BpeTrainer::fit(corpus.train, 3);
    const auto training = tok.encode(corpus.train), test = tok.encode(corpus.eval);
    if (tok.decode(training) != corpus.train || tok.decode(test) != corpus.eval)
        return 1;
    NGramLM model(tok.size());
    model.train(training);
    const CausalBatch batch(test);
    std::mt19937 rng(91);
    constexpr std::array logits{1., 20., 3.};
    return batch.inputs.front() == test.front() && batch.targets.front() == test[1] &&
                   std::isfinite(perplexity(model, test)) && top_k_sample(logits, 1, rng) == 1 &&
                   top_p_sample(logits, .5, rng) == 1 && temperature_sample(logits, .001, rng) == 1
               ? 0
               : 1;
}
