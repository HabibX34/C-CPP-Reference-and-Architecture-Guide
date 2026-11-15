//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.04.08] intersection_over_union — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Image layout and convolution dimensions are explicit. The backward pass accumulates
/// overlapping contributions. Crop randomness is seeded for reproducibility. Detection metrics
/// are evaluated on matched boxes and labels, separate from image classification.
/// Expected result: Convolution gradients agree with finite differences. The model classifies the
/// held-out noisy patterns and the detection fixture checks AP.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/vision/main.cpp
/// Platform: Windows, Linux and macOS
/// Build target: guide_6_04_08

#include "math.hpp"
#include "tape.hpp"
#include <array>
#include <map>
#include <random>

/// [6.04.01] ImageBatch: Holds grayscale image tensors and their aligned labels in the example.
/// Images have explicit height and width.
struct ImageBatch {
    std::vector<Tensor> images;
    std::vector<int> labels;
    void check() const {
        if (images.empty() || labels.size() != images.size())
            throw std::invalid_argument("batch");
        for (std::size_t i = 0; i < images.size(); ++i) {
            const auto s = images[i].shape;
            if (s.rows != images[0].shape.rows || s.cols != images[0].shape.cols ||
                (labels[i] != 0 && labels[i] != 1))
                throw std::invalid_argument("image/label");
        }
    }
};
/// [6.04.02] normalize_image: Applies (pixel-mean)/scale to each element. Frozen training
/// statistics should be reused for validation.
Tensor normalize_image(const Tensor &image, double mean, double scale) {
    if (!std::isfinite(mean) || !(scale > 0 && std::isfinite(scale)))
        throw std::invalid_argument("normalization");
    Tensor out = image;
    for (double &x : out.data)
        x = (x - mean) / scale;
    return out;
}
/// [6.04.03] random_crop: Samples a valid upper-left coordinate and copies a crop. This is a
/// simple spatial augmentation.
Tensor random_crop(const Tensor &image, std::size_t h, std::size_t w, std::mt19937 &rng) {
    if (!h || !w || h > image.shape.rows || w > image.shape.cols)
        throw std::invalid_argument("crop");
    const auto top = std::uniform_int_distribution<std::size_t>(0, image.shape.rows - h)(rng);
    const auto left = std::uniform_int_distribution<std::size_t>(0, image.shape.cols - w)(rng);
    Tensor crop(h, w);
    for (std::size_t y = 0; y < h; ++y)
        for (std::size_t x = 0; x < w; ++x)
            crop(y, x) = image(top + y, left + x);
    return crop;
}
/// [6.04.04] conv2d: Computes valid one-channel, stride-one cross-correlation. Deep-learning
/// frameworks commonly call this convolution.
Tensor conv2d(const Tensor &x, const Tensor &kernel) {
    if (kernel.shape.rows > x.shape.rows || kernel.shape.cols > x.shape.cols)
        throw std::invalid_argument("kernel shape");
    Tensor y(x.shape.rows - kernel.shape.rows + 1, x.shape.cols - kernel.shape.cols + 1);
    for (std::size_t r = 0; r < y.shape.rows; ++r)
        for (std::size_t c = 0; c < y.shape.cols; ++c)
            for (std::size_t kr = 0; kr < kernel.shape.rows; ++kr)
                for (std::size_t kc = 0; kc < kernel.shape.cols; ++kc)
                    y(r, c) += x(r + kr, c + kc) * kernel(kr, kc);
    return y;
}
struct ConvGrad {
    Tensor input, kernel;
};
/// [6.04.05] conv2d_backward: Accumulates input and kernel gradients using the forward indexing
/// map. Each output adjoint contributes to all receptive-field operands.
ConvGrad conv2d_backward(const Tensor &x, const Tensor &k, const Tensor &dy) {
    if (k.shape.rows > x.shape.rows || k.shape.cols > x.shape.cols ||
        dy.shape.rows != x.shape.rows - k.shape.rows + 1 ||
        dy.shape.cols != x.shape.cols - k.shape.cols + 1)
        throw std::invalid_argument("conv grad");
    ConvGrad result{Tensor(x.shape.rows, x.shape.cols), Tensor(k.shape.rows, k.shape.cols)};
    for (std::size_t r = 0; r < dy.shape.rows; ++r)
        for (std::size_t c = 0; c < dy.shape.cols; ++c)
            for (std::size_t kr = 0; kr < k.shape.rows; ++kr)
                for (std::size_t kc = 0; kc < k.shape.cols; ++kc) {
                    result.input(r + kr, c + kc) += dy(r, c) * k(kr, kc);
                    result.kernel(kr, kc) += dy(r, c) * x(r + kr, c + kc);
                }
    return result;
}
struct Pool {
    Tensor values;
    std::vector<std::size_t> argmax;
};
/// [6.04.06] max_pool2d: Applies 2×2 stride-two max pooling and stores an argmax index per output
/// for backpropagation.
Pool max_pool2d(const Tensor &x) {
    if (x.shape.rows % 2 || x.shape.cols % 2)
        throw std::invalid_argument("pool shape");
    Pool p{Tensor(x.shape.rows / 2, x.shape.cols / 2), {}};
    for (std::size_t r = 0; r < p.values.shape.rows; ++r)
        for (std::size_t c = 0; c < p.values.shape.cols; ++c) {
            std::size_t best = x.index(2 * r, 2 * c);
            for (std::size_t kr = 0; kr < 2; ++kr)
                for (std::size_t kc = 0; kc < 2; ++kc) {
                    const auto i = x.index(2 * r + kr, 2 * c + kc);
                    if (x.data[i] > x.data[best])
                        best = i;
                }
            p.values(r, c) = x.data[best];
            p.argmax.push_back(best);
        }
    return p;
}
/// [6.04.07] ConvNet: Combines convolution, ReLU, max pooling and an affine output. Its training
/// step updates both convolution and output weights.
struct ConvNet {
    Tensor kernel{3, 3};
    double weight = 1., bias = 0.;
    ConvNet() {
        kernel.data = {.08, .1, .07, .13, .11, .12, .09, .08, .07};
    }
    Pool features(const Tensor &image) const {
        if (image.shape.rows != 4 || image.shape.cols != 4)
            throw std::invalid_argument("4x4 input required");
        auto y = conv2d(image, kernel);
        for (auto &v : y.data)
            v = std::max(0., v);
        return max_pool2d(y);
    }
    double logit(const Tensor &image) const {
        return features(image).values.data[0] * weight + bias;
    }
    double train(const Tensor &image, int label) {
        if (label != 0 && label != 1)
            throw std::invalid_argument("label");
        const auto pooled = features(image);
        const auto feature = pooled.values.data[0];
        const auto z = feature * weight + bias;
        const auto d = 1. / (1. + std::exp(-z)) - label;
        Tensor dy(2, 2);
        if (feature > 0)
            dy.data[pooled.argmax[0]] = d * weight;
        const auto grad = conv2d_backward(image, kernel, dy);
        for (std::size_t i = 0; i < kernel.data.size(); ++i)
            kernel.data[i] -= .05 * grad.kernel.data[i];
        weight -= .05 * d * feature;
        bias -= .05 * d;
        return binary_cross_entropy_with_logits(z, label);
    }
};
struct Box {
    double x1, y1, x2, y2;
};
double area(const Box &b) {
    if (!std::isfinite(b.x1) || !std::isfinite(b.y1) || !std::isfinite(b.x2) ||
        !std::isfinite(b.y2) || b.x2 < b.x1 || b.y2 < b.y1)
        throw std::invalid_argument("box");
    const double n = (b.x2 - b.x1) * (b.y2 - b.y1);
    if (!std::isfinite(n))
        throw std::invalid_argument("box area");
    return n;
}
//# [6.04.08] intersection_over_union: Computes intersection area divided by union area for
//# axis-aligned boxes.
double intersection_over_union(const Box &a, const Box &b) {
    const double inter = std::max(0., std::min(a.x2, b.x2) - std::max(a.x1, b.x1)) *
                         std::max(0., std::min(a.y2, b.y2) - std::max(a.y1, b.y1));
    const double total = area(a) + area(b) - inter;
    return total > 0 ? inter / total : 0.;
}
struct Detection {
    Box box;
    int image, label;
    double score;
};
void ranked(std::vector<Detection> &rows, double threshold) {
    if (!(threshold > 0 && threshold <= 1))
        throw std::invalid_argument("IoU threshold");
    for (const auto &row : rows) {
        (void)area(row.box);
        if (!std::isfinite(row.score))
            throw std::invalid_argument("score");
    }
    std::stable_sort(rows.begin(), rows.end(), [](auto &a, auto &b) { return a.score > b.score; });
}
/// [6.04.09] non_max_suppression: Greedily keeps high-score detections and suppresses overlapping
/// candidates in the same image and class.
std::vector<Detection> non_max_suppression(std::vector<Detection> rows, double threshold) {
    ranked(rows, threshold);
    std::vector<Detection> kept;
    for (const auto &row : rows)
        if (std::none_of(kept.begin(), kept.end(), [&](const auto &old) {
                return old.image == row.image && old.label == row.label &&
                       intersection_over_union(old.box, row.box) > threshold;
            }))
            kept.push_back(row);
    return kept;
}
/// [6.04.10] mean_average_precision: Computes per-class AP from ranked one-to-one matches, then
/// averages classes with ground truth. The lab uses one IoU threshold.
double mean_average_precision(std::vector<Detection> rows, const std::vector<Detection> &truth,
                              double threshold) {
    ranked(rows, threshold);
    std::map<int, std::size_t> counts;
    for (const auto &row : truth) {
        (void)area(row.box);
        ++counts[row.label];
    }
    if (counts.empty())
        throw std::invalid_argument("ground truth");
    double mean = 0;
    for (const auto [label, count] : counts) {
        std::vector<bool> used(truth.size());
        std::vector<double> precision;
        std::vector<bool> hits;
        std::size_t correct = 0;
        for (const auto &row : rows) {
            if (row.label != label)
                continue;
            double best = threshold;
            std::size_t match = truth.size();
            for (std::size_t i = 0; i < truth.size(); ++i) {
                if (used[i] || truth[i].image != row.image || truth[i].label != label)
                    continue;
                const double overlap = intersection_over_union(row.box, truth[i].box);
                if (overlap > best || (overlap == best && match == truth.size())) {
                    best = overlap;
                    match = i;
                }
            }
            const bool hit = match != truth.size();
            if (hit) {
                used[match] = true;
                ++correct;
            }
            hits.push_back(hit);
            precision.push_back(static_cast<double>(correct) / hits.size());
        }
        double envelope = 0, sum = 0;
        for (std::size_t i = hits.size(); i-- > 0;) {
            envelope = std::max(envelope, precision[i]);
            if (hits[i])
                sum += envelope;
        }
        mean += sum / count;
    }
    return mean / counts.size();
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    Tensor horizontal(4, 4), vertical(4, 4), kernel(3, 3), adjoint(2, 2);
    for (std::size_t i = 0; i < 4; ++i) {
        horizontal(1, i) = 1;
        vertical(i, 1) = 1;
    }
    ImageBatch batch{{normalize_image(horizontal, 0, 1), normalize_image(vertical, 0, 1)}, {1, 0}};
    batch.check();
    std::mt19937 rng(43);
    if (random_crop(horizontal, 2, 2, rng).shape.count() != 4)
        return 1;
    std::fill(adjoint.data.begin(), adjoint.data.end(), 1.);
    const auto grad = conv2d_backward(horizontal, kernel, adjoint);
    const auto numeric = finite_difference_gradient(
        [&](std::span<const double> w) {
            std::copy(w.begin(), w.end(), kernel.data.begin());
            return reduce_sum(conv2d(horizontal, kernel).data);
        },
        kernel.data, 1e-5);
    if (!gradient_check(grad.kernel.data, numeric, 1e-8))
        return 1;
    ConvNet model;
    for (int epoch = 0; epoch < 300; ++epoch)
        for (std::size_t i = 0; i < batch.images.size(); ++i)
            model.train(batch.images[i], batch.labels[i]);
    auto held_h = horizontal, held_v = vertical;
    held_h(3, 3) = .05;
    held_v(3, 3) = .05;
    const Detection expected{{0, 0, 2, 2}, 0, 1, 1.};
    const Detection duplicate{{0, 0, 2, 2}, 0, 1, .5};
    const auto kept = non_max_suppression({expected, duplicate}, .5);
    return model.logit(held_h) > 0 && model.logit(held_v) < 0 && kept.size() == 1 &&
                   mean_average_precision(kept, {expected}, .5) == 1
               ? 0
               : 1;
}
