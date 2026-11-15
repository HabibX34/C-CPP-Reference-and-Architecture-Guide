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

#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

inline void validate_step(std::span<const double> weights, std::span<const double> grad,
                          double lr) {
    auto invalid = [](double v) { return !std::isfinite(v); };
    if (weights.size() != grad.size() || !(lr > 0 && std::isfinite(lr)) ||
        std::any_of(weights.begin(), weights.end(), invalid) ||
        std::any_of(grad.begin(), grad.end(), invalid))
        throw std::invalid_argument("step");
}
inline void sgd_step(std::span<double> weights, std::span<const double> grad, double lr) {
    validate_step(weights, grad, lr);
    for (std::size_t i = 0; i < weights.size(); ++i)
        weights[i] -= lr * grad[i];
}
inline void momentum_step(std::span<double> weights, std::span<double> velocity,
                          std::span<const double> grad, double lr, double beta) {
    validate_step(weights, grad, lr);
    if (velocity.size() != weights.size() || !(beta >= 0 && beta < 1))
        throw std::invalid_argument("momentum");
    for (std::size_t i = 0; i < weights.size(); ++i) {
        velocity[i] = beta * velocity[i] + grad[i];
        weights[i] -= lr * velocity[i];
    }
}
struct AdamState {
    std::vector<double> m, v;
    unsigned step{};
    explicit AdamState(std::size_t n) : m(n), v(n) {}
};
inline void adamw_step(std::span<double> weights, std::span<const double> grad, AdamState &state,
                       double lr, double decay) {
    validate_step(weights, grad, lr);
    if (state.m.size() != weights.size() || state.v.size() != weights.size() ||
        !(decay >= 0 && std::isfinite(decay)) || state.step == 1000000000)
        throw std::invalid_argument("AdamW state");
    ++state.step;
    const double c1 = 1 - std::pow(.9, state.step);
    const double c2 = 1 - std::pow(.999, state.step);
    for (std::size_t i = 0; i < weights.size(); ++i) {
        state.m[i] = .9 * state.m[i] + .1 * grad[i];
        state.v[i] = .999 * state.v[i] + .001 * grad[i] * grad[i];
        const double direction = (state.m[i] / c1) / (std::sqrt(state.v[i] / c2) + 1e-8);
        weights[i] -= lr * (direction + decay * weights[i]);
    }
}
inline double clip_grad_norm(std::span<double> gradients, double limit) {
    if (!(limit > 0 && std::isfinite(limit)))
        throw std::invalid_argument("clip limit");
    double norm = 0;
    for (double g : gradients) {
        if (!std::isfinite(g))
            throw std::invalid_argument("gradient");
        norm = std::hypot(norm, g);
    }
    if (!std::isfinite(norm))
        throw std::overflow_error("gradient norm");
    if (norm > limit)
        for (double &g : gradients)
            g *= limit / norm;
    return norm;
}
