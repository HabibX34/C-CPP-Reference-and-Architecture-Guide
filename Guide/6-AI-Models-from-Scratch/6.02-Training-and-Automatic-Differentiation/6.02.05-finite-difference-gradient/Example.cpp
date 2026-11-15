//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.05] finite_difference_gradient — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: The tape records scalar operations in forward order and accumulates derivatives in
/// reverse order. Clear gradients between optimization steps. A finite-difference comparison
/// checks the derivative independently of the backpropagation implementation.
/// Expected result: Centered differences agree with analytic gradients. Training lowers held-out
/// error and the parameters round-trip.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/autodiff/main.cpp
/// Platform: Windows, Linux and macOS
/// Build target: guide_6_02_05

#include "checkpoint.hpp"
#include "optim.hpp"
#include "tape.hpp"
#include <array>
#include <numeric>
#include <random>

struct Point {
    double x, y;
};
/// [6.02.11] BatchIterator: Builds a seeded order over training-example indices and yields
/// bounded batches.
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
/// [6.02.12] train_epoch: Loops over training batches, constructs a tape per batch and updates
/// the model from mean loss.
double train_epoch(std::vector<double> &w, std::span<const Point> data, BatchIterator batches,
                   double rate) {
    if (w.size() != 2 || data.empty() || batches.order.size() != data.size())
        throw std::invalid_argument("training data");
    double sum = 0;
    for (std::size_t i = 0; i < data.size(); i += batches.width) {
        const auto batch = batches.at(i);
        /// [6.02.02] Tape: Stores scalar primal values, local derivative edges and accumulated adjoints
        /// in creation order.
        Tape tape;
        auto slope = tape.scalar(w[0]), bias = tape.scalar(w[1]);
        auto loss = tape.scalar(0);
        for (auto index : batch) {
            const auto p = data[index];
            const auto d = slope * p.x + bias - p.y;
            loss = loss + d * d;
        }
        sum += loss.value();
        /// [6.02.03] backward: Seeds the output adjoint with one and traverses nodes in reverse
        /// topological order, accumulating chain-rule contributions.
        tape.backward(loss / static_cast<double>(batch.size()));
        const std::array grad{slope.grad(), bias.grad()};
        /// [6.02.07] sgd_step: Applies parameter -= learning_rate × gradient.
        sgd_step(w, grad, rate);
    }
    return sum / data.size();
}
/// [6.02.13] evaluate: Computes mean squared prediction error without mutating weights.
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
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    Tape tape;
    const auto x = tape.scalar(3), y = tape.scalar(2);
    tape.backward(x * x * y + exp(y));
    //# [6.02.05] finite_difference_gradient: Approximates derivatives by centered perturbations of
    //# each parameter. It requires two forward evaluations per scalar parameter.
    const auto finite = finite_difference_gradient(
        [](std::span<const double> p) { return p[0] * p[0] * p[1] + std::exp(p[1]); }, {3, 2},
        1e-5);
    /// [6.02.06] gradient_check: Compares gradients using an absolute-plus-relative tolerance. It
    /// detects local derivative and indexing errors.
    if (!gradient_check(std::array{x.grad(), y.grad()}, finite, 1e-7))
        return 1;
    /// [6.02.04] zero_grad: Resets accumulated adjoints without changing primals or graph edges.
    tape.zero_grad();
    if (x.grad() != 0)
        return 1;
    std::array probe{3., 4.}, weights{1., -1.}, velocity{0., 0.};
    /// [6.02.10] clip_grad_norm: Computes a stable L2 norm and rescales the whole vector only if it
    /// exceeds the cap.
    if (clip_grad_norm(probe, 1) != 5)
        return 1;
    /// [6.02.08] momentum_step: Accumulates an exponential velocity and steps weights with it. This
    /// example uses velocity = beta*velocity + gradient.
    momentum_step(weights, velocity, probe, .1, .9);
    AdamState adam(2);
    /// [6.02.09] adamw_step: Applies bias-corrected moment estimates and decoupled weight decay. Step
    /// number participates in bias correction.
    adamw_step(weights, probe, adam, .01, .01);

    constexpr std::array train{Point{-2, -3}, Point{-1, -1}, Point{0, 1}, Point{1, 3}, Point{2, 5}};
    constexpr std::array test{Point{.5, 2}, Point{1.5, 4}};
    std::vector<double> w{0, 0};
    const double before = evaluate(w, test);
    for (unsigned epoch = 0; epoch < 60; ++epoch)
        (void)train_epoch(w, train, BatchIterator(train.size(), 3, 37 + epoch), .08);
    /// [6.02.14] Checkpoint: Serializes a versioned finite parameter vector and validates it on read.
    /// The example persists weights for an SGD fixture.
    Checkpoint::save(argv[1], w);
    return Checkpoint::load(argv[1], 2) == w && evaluate(w, test) < before * .001 ? 0 : 1;
}
