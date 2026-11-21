//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Scalar tensor operations and stable losses
//! ============================================================================
/// Target  Windows, Linux and macOS
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// Checks a non-square product, a transposed view, stable logits and BCE at a large positive logit.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

/// [6.01.03] TensorShape: Carries rows and columns and computes a checked product. Shape and
/// storage are validated together.
struct TensorShape {
    std::size_t rows, cols;
    std::size_t count() const {
        constexpr std::size_t max = 1 << 22;
        if (!rows || !cols || rows > max / cols)
            throw std::length_error("shape");
        return rows * cols;
    }
};
/// [6.01.02] TensorStorage: A contiguous owning backing store for scalar CPU values.
using TensorStorage = std::vector<double>;
/// [6.01.01] Tensor: Owns a row-major matrix of double values with checked shape and element
/// access.
struct Tensor {
    TensorShape shape;
    TensorStorage data;
    Tensor(std::size_t rows, std::size_t cols) : shape{rows, cols}, data(shape.count(), 0.) {}
    std::size_t index(std::size_t r, std::size_t c) const {
        if (r >= shape.rows || c >= shape.cols)
            throw std::out_of_range("tensor index");
        return r * shape.cols + c;
    }
    double &operator()(std::size_t r, std::size_t c) {
        return data[index(r, c)];
    }
    double operator()(std::size_t r, std::size_t c) const {
        return data[index(r, c)];
    }
};
/// [6.01.04] strided_view: Maps two logical indices through explicit row and column strides over
/// borrowed storage. A transpose can be a view.
struct strided_view {
    std::span<const double> buffer;
    TensorShape shape;
    std::size_t row_stride, col_stride;
    double operator()(std::size_t r, std::size_t c) const {
        if (r >= shape.rows || c >= shape.cols || !row_stride || !col_stride || buffer.empty())
            throw std::out_of_range("view");
        const auto last = buffer.size() - 1;
        if (r > last / row_stride || c > (last - r * row_stride) / col_stride)
            throw std::out_of_range("view storage");
        return buffer[r * row_stride + c * col_stride];
    }
};
/// [6.01.05] matmul: Computes C[i,j] = sum_k A[i,k] B[k,j] using a scalar CPU loop with row-major
/// storage.
inline Tensor matmul(const Tensor &a, const Tensor &b) {
    if (a.shape.cols != b.shape.rows)
        throw std::invalid_argument("matmul shapes");
    Tensor c(a.shape.rows, b.shape.cols);
    for (std::size_t i = 0; i < a.shape.rows; ++i)
        for (std::size_t k = 0; k < a.shape.cols; ++k)
            for (std::size_t j = 0; j < b.shape.cols; ++j)
                c(i, j) += a(i, k) * b(k, j);
    return c;
}
/// [6.01.06] add_bias: Broadcasts a bias vector across matrix rows. This is the affine offset in
/// a dense layer.
inline Tensor add_bias(const Tensor &x, std::span<const double> bias) {
    if (bias.size() != x.shape.cols)
        throw std::invalid_argument("bias shape");
    Tensor y = x;
    for (std::size_t i = 0; i < x.shape.rows; ++i)
        for (std::size_t j = 0; j < x.shape.cols; ++j)
            y(i, j) += bias[j];
    return y;
}
/// [6.01.07] reduce_sum: Performs an ordered scalar sum of all elements. Floating-point
/// accumulation has rounding error.
inline double reduce_sum(std::span<const double> x) {
    return std::accumulate(x.begin(), x.end(), 0.);
}
inline double maximum(std::span<const double> x) {
    if (x.empty() || std::any_of(x.begin(), x.end(), [](double v) { return !std::isfinite(v); }))
        throw std::invalid_argument("logits");
    return *std::max_element(x.begin(), x.end());
}
/// [6.01.08] logsumexp: Computes log(sum(exp(x))) by subtracting the maximum before
/// exponentiating.
inline double logsumexp(std::span<const double> x) {
    const double m = maximum(x);
    double total = 0;
    for (double v : x)
        total += std::exp(v - m);
    return m + std::log(total);
}
/// [6.01.09] softmax: Converts logits to normalized probabilities using a shifted exponential.
inline std::vector<double> softmax(std::span<const double> x) {
    const double m = maximum(x);
    std::vector<double> p;
    p.reserve(x.size());
    for (double v : x)
        p.push_back(std::exp(v - m));
    const double total = reduce_sum(p);
    for (double &v : p)
        v /= total;
    return p;
}
/// [6.01.10] cross_entropy: Computes negative log-likelihood for one target class as logsumexp
/// minus the target logit.
inline double cross_entropy(std::span<const double> x, std::size_t target) {
    if (target >= x.size())
        throw std::out_of_range("label");
    const double m = maximum(x);
    double total = 0;
    for (double v : x)
        total += std::exp(v - m);
    return (m - x[target]) + std::log(total);
}
//# [6.01.11] binary_cross_entropy_with_logits: Computes binary logistic loss with max, abs and
//# log1p to avoid unstable explicit probabilities.
inline double binary_cross_entropy_with_logits(double x, double y) {
    if (!std::isfinite(x) || !(y >= 0 && y <= 1))
        throw std::invalid_argument("BCE");
    return std::max(x, 0.) - x * y + std::log1p(std::exp(-std::abs(x)));
}
