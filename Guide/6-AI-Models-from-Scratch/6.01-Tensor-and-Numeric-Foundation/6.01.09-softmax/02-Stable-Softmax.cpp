//! [6.01.09] Stable softmax, extreme logits and translation invariance
/// Build: cmake --build build --target guide_extra_stable_softmax
/// The naive exp(1000) overflows. Subtracting the maximum preserves the exact
/// probability ratios while keeping every exponential in the range (0, 1].

#include <algorithm> /// std::max_element selects the largest finite logit.
#include <array>
#include <cmath>     /// exp, isfinite and abs implement the numeric operations.
#include <span>
#include <stdexcept>
#include <vector>

std::vector<double> stable_softmax(std::span<const double> logits) {
    /// Reject an empty reduction and impose a memory budget before allocation.
    if (logits.empty() || logits.size() > (1u << 20))
        throw std::invalid_argument("softmax size");
    for (double value : logits) {
        /// NaN would poison comparisons; infinity makes infinity-minus-infinity undefined.
        if (!std::isfinite(value))
            throw std::invalid_argument("softmax requires finite logits");
    }
    const double maximum = *std::max_element(logits.begin(), logits.end());
    std::vector<double> probabilities(logits.size());
    double denominator = 0.0;
    for (std::size_t i = 0; i < logits.size(); ++i) {
        /// At least one shifted value is zero, so the denominator is at least one.
        probabilities[i] = std::exp(logits[i] - maximum);
        denominator += probabilities[i];
    }
    for (double &probability : probabilities)
        probability /= denominator; /// Normalize the positive weights into probabilities.
    return probabilities;
}

int main() {
    //# Adding a constant to every logit must leave the distribution unchanged.
    constexpr std::array<double, 3> large{1000, 1001, 1002};
    constexpr std::array<double, 3> shifted{-1000, -999, -998};
    const auto a = stable_softmax(large);
    const auto b = stable_softmax(shifted);
    double total = 0.0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (!std::isfinite(a[i]) || std::abs(a[i] - b[i]) > 1e-12)
            return 1;
        total += a[i];
    }
    if (std::abs(total - 1.0) > 1e-12 || !(a[0] < a[1] && a[1] < a[2]))
        return 1;
    //# An empty batch is an input-contract error, rather than an empty distribution.
    try {
        (void)stable_softmax({});
        return 1;
    } catch (const std::invalid_argument &) {
        return 0;
    }
}
