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
#include <cmath>
#include <cstddef>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

struct TensorShape {
    std::size_t rows, cols;
    std::size_t count() const {
        constexpr std::size_t max = 1 << 22;
        if (!rows || !cols || rows > max / cols)
            throw std::length_error("shape");
        return rows * cols;
    }
};
using TensorStorage = std::vector<double>;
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
inline Tensor add_bias(const Tensor &x, std::span<const double> bias) {
    if (bias.size() != x.shape.cols)
        throw std::invalid_argument("bias shape");
    Tensor y = x;
    for (std::size_t i = 0; i < x.shape.rows; ++i)
        for (std::size_t j = 0; j < x.shape.cols; ++j)
            y(i, j) += bias[j];
    return y;
}
inline double reduce_sum(std::span<const double> x) {
    return std::accumulate(x.begin(), x.end(), 0.);
}
inline double maximum(std::span<const double> x) {
    if (x.empty() || std::any_of(x.begin(), x.end(), [](double v) { return !std::isfinite(v); }))
        throw std::invalid_argument("logits");
    return *std::max_element(x.begin(), x.end());
}
inline double logsumexp(std::span<const double> x) {
    const double m = maximum(x);
    double total = 0;
    for (double v : x)
        total += std::exp(v - m);
    return m + std::log(total);
}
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
inline double cross_entropy(std::span<const double> x, std::size_t target) {
    if (target >= x.size())
        throw std::out_of_range("label");
    const double m = maximum(x);
    double total = 0;
    for (double v : x)
        total += std::exp(v - m);
    return (m - x[target]) + std::log(total);
}
inline double binary_cross_entropy_with_logits(double x, double y) {
    if (!std::isfinite(x) || !(y >= 0 && y <= 1))
        throw std::invalid_argument("BCE");
    return std::max(x, 0.) - x * y + std::log1p(std::exp(-std::abs(x)));
}
