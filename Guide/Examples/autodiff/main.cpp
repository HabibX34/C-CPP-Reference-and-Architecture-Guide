//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Reverse mode gradients optimizer and linear training
//! ============================================================================
/// Target  Windows, Linux and macOS
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// Centered differences agree with analytic gradients. Training lowers held-out error and the
/// parameters round-trip.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include "checkpoint.hpp"
#include "optim.hpp"
#include "tape.hpp"
#include <array>
#include <numeric>
#include <random>

struct Point {
    double x, y;
};
struct BatchIterator {
    std::vector<std::size_t> order;
    std::size_t width;
    BatchIterator(std::size_t count, std::size_t batch, unsigned seed)
        : order(count), width(batch) {
        if (!count || !batch)
            throw std::invalid_argument("batch");
        std::iota(order.begin(), order.end(), std::size_t{0});
        std::mt19937 rng(seed);
        std::shuffle(order.begin(), order.end(), rng);
    }
    std::span<const std::size_t> at(std::size_t offset) const {
        if (offset >= order.size())
            return {};
        return std::span(order).subspan(offset, std::min(width, order.size() - offset));
    }
};
double train_epoch(std::vector<double> &w, std::span<const Point> data, BatchIterator batches,
                   double rate) {
    if (w.size() != 2 || data.empty() || batches.order.size() != data.size())
        throw std::invalid_argument("training data");
    double sum = 0;
    for (std::size_t i = 0; i < data.size(); i += batches.width) {
        const auto batch = batches.at(i);
        Tape tape;
        auto slope = tape.scalar(w[0]), bias = tape.scalar(w[1]);
        auto loss = tape.scalar(0);
        for (auto index : batch) {
            const auto p = data[index];
            const auto d = slope * p.x + bias - p.y;
            loss = loss + d * d;
        }
        sum += loss.value();
        tape.backward(loss / static_cast<double>(batch.size()));
        const std::array grad{slope.grad(), bias.grad()};
        sgd_step(w, grad, rate);
    }
    return sum / data.size();
}
double evaluate(std::span<const double> w, std::span<const Point> rows) {
    if (w.size() != 2 || rows.empty())
        throw std::invalid_argument("evaluation");
    double sum = 0;
    for (const auto p : rows) {
        const double d = w[0] * p.x + w[1] - p.y;
        sum += d * d;
    }
    return sum / rows.size();
}
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    Tape tape;
    const auto x = tape.scalar(3), y = tape.scalar(2);
    tape.backward(x * x * y + exp(y));
    const auto finite = finite_difference_gradient(
        [](std::span<const double> p) { return p[0] * p[0] * p[1] + std::exp(p[1]); }, {3, 2},
        1e-5);
    if (!gradient_check(std::array{x.grad(), y.grad()}, finite, 1e-7))
        return 1;
    tape.zero_grad();
    if (x.grad() != 0)
        return 1;
    std::array probe{3., 4.}, weights{1., -1.}, velocity{0., 0.};
    if (clip_grad_norm(probe, 1) != 5)
        return 1;
    momentum_step(weights, velocity, probe, .1, .9);
    AdamState adam(2);
    adamw_step(weights, probe, adam, .01, .01);

    constexpr std::array train{Point{-2, -3}, Point{-1, -1}, Point{0, 1}, Point{1, 3}, Point{2, 5}};
    constexpr std::array test{Point{.5, 2}, Point{1.5, 4}};
    std::vector<double> w{0, 0};
    const double before = evaluate(w, test);
    for (unsigned epoch = 0; epoch < 60; ++epoch)
        (void)train_epoch(w, train, BatchIterator(train.size(), 3, 37 + epoch), .08);
    Checkpoint::save(argv[1], w);
    return Checkpoint::load(argv[1], 2) == w && evaluate(w, test) < before * .001 ? 0 : 1;
}
