//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Regression logistic classification and XOR MLP
//! ============================================================================
/// Target  Windows, Linux and macOS
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The regression and classifier check fitted values. The MLP learns the complete XOR truth table.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include "optim.hpp"
#include "tape.hpp"
#include <array>
#include <random>

using Vector = std::vector<Variable>;
struct Linear {
    std::size_t in, out, offset;
    Vector operator()(std::span<const Variable> x, std::span<const Variable> w) const {
        if (x.size() != in || offset + out * (in + 1) > w.size())
            throw std::invalid_argument("dense shape");
        Vector result;
        for (std::size_t j = 0; j < out; ++j) {
            const auto row = offset + j * (in + 1);
            auto z = w[row + in];
            for (std::size_t i = 0; i < in; ++i)
                z = z + x[i] * w[row + i];
            result.push_back(z);
        }
        return result;
    }
};
Variable ReLU(Variable x) {
    return x.value() > 0 ? x : x.tape->scalar(0);
}
Variable GELU(Variable x) {
    return x * .5 * (tanh((x + x * x * x * .044715) * .7978845608028654) + 1.);
}
struct Dropout {
    double p;
    Variable operator()(Variable x, std::mt19937 &rng, bool training) const {
        if (!(p >= 0 && p < 1))
            throw std::invalid_argument("dropout p");
        if (!training)
            return x;
        return std::bernoulli_distribution(1 - p)(rng) ? x / (1 - p) : x.tape->scalar(0);
    }
};
Variable binary_loss(Variable x, double y) {
    return x.value() >= 0 ? x * (1 - y) + log(exp(x * -1.) + 1.) : x * -y + log(exp(x) + 1.);
}
struct LinearRegression {
    double slope{}, bias{};
    double predict(double x) const {
        return slope * x + bias;
    }
    void fit(std::span<const double> x, std::span<const double> y) {
        if (x.empty() || x.size() != y.size())
            throw std::invalid_argument("regression");
        for (int epoch = 0; epoch < 120; ++epoch) {
            double ds = 0, db = 0;
            for (std::size_t i = 0; i < x.size(); ++i) {
                const double e = predict(x[i]) - y[i];
                ds += 2 * e * x[i];
                db += 2 * e;
            }
            slope -= .05 * ds / x.size();
            bias -= .05 * db / x.size();
        }
    }
};
struct LogisticRegression {
    double slope{}, bias{};
    double logit(double x) const {
        return slope * x + bias;
    }
    void fit(std::span<const double> x, std::span<const int> y) {
        if (x.empty() || x.size() != y.size())
            throw std::invalid_argument("classification");
        for (int epoch = 0; epoch < 150; ++epoch) {
            double ds = 0, db = 0;
            for (std::size_t i = 0; i < x.size(); ++i) {
                const double z = logit(x[i]);
                const double e = 1. / (1. + std::exp(-z)) - y[i];
                ds += e * x[i];
                db += e;
            }
            slope -= .2 * ds / x.size();
            bias -= .2 * db / x.size();
        }
    }
};
struct MLP {
    static constexpr std::size_t n = 4 * 3 + 5;
    Variable operator()(const std::array<Variable, 2> &input, const Vector &w) const {
        auto hidden = Linear{2, 4, 0}(input, w);
        for (auto &h : hidden)
            h = GELU(h);
        return Linear{4, 1, 12}(hidden, w).front();
    }
};
double mean_squared_error(std::span<const double> p, std::span<const double> y) {
    if (p.empty() || p.size() != y.size())
        throw std::invalid_argument("MSE shape");
    double sum = 0;
    for (std::size_t i = 0; i < p.size(); ++i)
        sum += (p[i] - y[i]) * (p[i] - y[i]);
    return sum / p.size();
}
double classification_accuracy(std::span<const int> p, std::span<const int> y) {
    if (p.empty() || p.size() != y.size())
        throw std::invalid_argument("accuracy shape");
    std::size_t correct = 0;
    for (std::size_t i = 0; i < p.size(); ++i)
        correct += p[i] == y[i];
    return static_cast<double>(correct) / p.size();
}
std::array<int, 4> confusion_matrix(std::span<const int> p, std::span<const int> y) {
    if (p.size() != y.size())
        throw std::invalid_argument("confusion shape");
    std::array<int, 4> result{};
    for (std::size_t i = 0; i < p.size(); ++i) {
        if ((p[i] != 0 && p[i] != 1) || (y[i] != 0 && y[i] != 1))
            throw std::invalid_argument("class");
        ++result[2 * y[i] + p[i]];
    }
    return result;
}
int main() {
    constexpr std::array x{-2., -1., 1., 2.}, y{-3., -1., 3., 5.};
    constexpr std::array label{0, 0, 1, 1};
    LinearRegression lr;
    lr.fit(x, y);
    LogisticRegression logreg;
    logreg.fit(x, label);
    const std::array predictions{lr.predict(-2), lr.predict(-1), lr.predict(1), lr.predict(2)};
    if (mean_squared_error(predictions, y) > 1e-5 || logreg.logit(-1) >= 0 || logreg.logit(1) <= 0)
        return 1;

    constexpr std::array<std::array<double, 2>, 4> bits{{{-1, -1}, {-1, 1}, {1, -1}, {1, 1}}};
    constexpr std::array targets{0, 1, 1, 0};
    std::mt19937 rng(41);
    std::uniform_real_distribution<double> init(-.4, .4);
    std::vector<double> p(MLP::n);
    for (double &w : p)
        w = init(rng);
    AdamState state(p.size());
    std::array<int, 4> guessed{};
    for (int step = 0; step <= 250; ++step) {
        Tape tape;
        auto check = tape.scalar(-1.);
        if (ReLU(check).value() != 0. || Dropout{.2}(check, rng, false).value() != -1.)
            return 1;
        Vector w;
        for (double v : p)
            w.push_back(tape.scalar(v));
        auto loss = tape.scalar(0.);
        for (std::size_t i = 0; i < bits.size(); ++i) {
            const auto z = MLP{}({tape.scalar(bits[i][0]), tape.scalar(bits[i][1])}, w);
            guessed[i] = z.value() > 0;
            loss = loss + binary_loss(z, targets[i]);
        }
        if (step == 250)
            break;
        tape.backward(loss / 4.);
        std::vector<double> grad;
        for (const auto v : w)
            grad.push_back(v.grad());
        adamw_step(p, grad, state, .03, 0.);
    }
    return classification_accuracy(guessed, targets) == 1 &&
                   confusion_matrix(guessed, targets) == std::array{2, 0, 0, 2}
               ? 0
               : 1;
}
