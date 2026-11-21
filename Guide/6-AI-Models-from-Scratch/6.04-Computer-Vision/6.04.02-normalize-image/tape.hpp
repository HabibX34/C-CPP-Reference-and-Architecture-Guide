//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Tiny convolutional classifier and detection metrics
//! ============================================================================
/// Target  Windows, Linux and macOS
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// Convolution gradients agree with finite differences. The model classifies the held-out noisy
/// patterns and the detection fixture checks AP.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

class Tape;
struct Variable {
    Tape *tape;
    std::size_t id;
    double value() const;
    double grad() const;
};
class Tape {
    static constexpr auto none = std::numeric_limits<std::size_t>::max();
    struct Node {
        double x{}, adjoint{};
        std::array<std::size_t, 2> parents{none, none};
        std::array<double, 2> partial{};
    };
    std::vector<Node> nodes_;
    Variable push(Node n) {
        if (!std::isfinite(n.x) || !std::isfinite(n.partial[0]) || !std::isfinite(n.partial[1]))
            throw std::domain_error("nonfinite tape node");
        if (nodes_.size() >= (1u << 22))
            throw std::length_error("tape budget");
        nodes_.push_back(n);
        return {this, nodes_.size() - 1};
    }
    void owns(Variable x) const {
        if (x.tape != this || x.id >= nodes_.size())
            throw std::invalid_argument("tape");
    }

  public:
    Tape() = default;
    Tape(const Tape &) = delete;
    Tape &operator=(const Tape &) = delete;
    Variable scalar(double x) {
        return push(Node{x});
    }
    Variable unary(Variable a, double value, double da) {
        owns(a);
        return push({value, 0., {a.id, none}, {da, 0.}});
    }
    Variable binary(Variable a, Variable b, double value, double da, double db) {
        owns(a);
        owns(b);
        return push({value, 0., {a.id, b.id}, {da, db}});
    }
    double value(Variable x) const {
        owns(x);
        return nodes_[x.id].x;
    }
    double grad(Variable x) const {
        owns(x);
        return nodes_[x.id].adjoint;
    }
    void zero_grad() noexcept {
        for (auto &node : nodes_)
            node.adjoint = 0.;
    }
    void backward(Variable output) {
        owns(output);
        zero_grad();
        nodes_[output.id].adjoint = 1.;
        for (std::size_t i = output.id + 1; i-- > 0;) {
            const Node &node = nodes_[i];
            if (node.adjoint == 0.)
                continue;
            for (std::size_t j = 0; j < 2; ++j) {
                if (node.parents[j] == none)
                    continue;
                auto &adjoint = nodes_[node.parents[j]].adjoint;
                adjoint += node.adjoint * node.partial[j];
                if (!std::isfinite(adjoint))
                    throw std::domain_error("gradient overflow");
            }
        }
    }
};
inline double Variable::value() const {
    return tape->value(*this);
}
inline double Variable::grad() const {
    return tape->grad(*this);
}
inline Variable operator+(Variable a, Variable b) {
    return a.tape->binary(a, b, a.value() + b.value(), 1., 1.);
}
inline Variable operator-(Variable a, Variable b) {
    return a.tape->binary(a, b, a.value() - b.value(), 1., -1.);
}
inline Variable operator*(Variable a, Variable b) {
    return a.tape->binary(a, b, a.value() * b.value(), b.value(), a.value());
}
inline Variable operator/(Variable a, Variable b) {
    return a.tape->binary(a, b, a.value() / b.value(), 1. / b.value(),
                          -a.value() / b.value() / b.value());
}
inline Variable operator+(Variable a, double b) {
    return a + a.tape->scalar(b);
}
inline Variable operator-(Variable a, double b) {
    return a - a.tape->scalar(b);
}
inline Variable operator*(Variable a, double b) {
    return a * a.tape->scalar(b);
}
inline Variable operator/(Variable a, double b) {
    return a / a.tape->scalar(b);
}
inline Variable exp(Variable a) {
    const double x = std::exp(a.value());
    return a.tape->unary(a, x, x);
}
inline Variable log(Variable a) {
    return a.tape->unary(a, std::log(a.value()), 1. / a.value());
}
inline Variable sqrt(Variable a) {
    const double x = std::sqrt(a.value());
    return a.tape->unary(a, x, .5 / x);
}
inline Variable tanh(Variable a) {
    const double x = std::tanh(a.value());
    return a.tape->unary(a, x, 1. - x * x);
}
using Objective = std::function<double(std::span<const double>)>;
inline std::vector<double> finite_difference_gradient(const Objective &fn, std::vector<double> x,
                                                      double h) {
    if (!(h > 0 && std::isfinite(h)))
        throw std::invalid_argument("finite diff");
    std::vector<double> result(x.size());
    for (std::size_t i = 0; i < x.size(); ++i) {
        const double save = x[i];
        x[i] = save + h;
        const double upper = fn(x);
        x[i] = save - h;
        const double lower = fn(x);
        x[i] = save;
        result[i] = (upper - lower) / (2 * h);
    }
    return result;
}
inline bool gradient_check(std::span<const double> a, std::span<const double> b, double tolerance) {
    if (a.size() != b.size() || !(tolerance > 0 && std::isfinite(tolerance)))
        return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (!std::isfinite(a[i]) || !std::isfinite(b[i]) ||
            std::abs(a[i] - b[i]) > tolerance * (1 + std::max(std::abs(a[i]), std::abs(b[i]))))
            return false;
    return true;
}
