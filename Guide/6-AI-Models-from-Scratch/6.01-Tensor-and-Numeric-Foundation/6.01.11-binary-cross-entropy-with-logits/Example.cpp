//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.01.11] binary_cross_entropy_with_logits — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Tensor storage owns contiguous memory; views retain shape and strides. Matrix
/// dimensions are M by K times K by N. Stable log-sum-exp and softmax subtract the maximum before
/// exponentiating to avoid overflow.
/// Expected result: Checks a non-square product, a transposed view, stable logits and BCE at a
/// large positive logit.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/cpu_tensor/main.cpp
/// Platform: Windows, Linux and macOS
/// Build target: guide_6_01_11

#include "math.hpp"
#include <array>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    /// [6.01.01] Tensor: Owns a row-major matrix of double values with checked shape and element
    /// access.
    Tensor a(2, 3), b(3, 2);
    a.data = {1, 2, 3, 4, 5, 6};
    b.data = {1, 0, 0, 1, 1, 1};
    /// [6.01.04] strided_view: Maps two logical indices through explicit row and column strides over
    /// borrowed storage. A transpose can be a view.
    const strided_view transpose{a.data, {3, 2}, 1, 3};
    if (transpose(2, 1) != 6)
        return 1;
    /// [6.01.05] matmul: Computes C[i,j] = sum_k A[i,k] B[k,j] using a scalar CPU loop with row-major
    /// storage.
    /// [6.01.06] add_bias: Broadcasts a bias vector across matrix rows. This is the affine offset in
    /// a dense layer.
    const auto c = add_bias(matmul(a, b), std::array{1., -1.});
    /// [6.01.02] TensorStorage: A contiguous owning backing store for scalar CPU values.
    if (c.data != TensorStorage{5, 4, 11, 10})
        return 1;
    constexpr std::array logits{1000., 1001.};
    /// [6.01.09] softmax: Converts logits to normalized probabilities using a shifted exponential.
    const auto p = softmax(logits);
    /// [6.01.07] reduce_sum: Performs an ordered scalar sum of all elements. Floating-point
    /// accumulation has rounding error.
    if (std::abs(reduce_sum(p) - 1) > 1e-12)
        return 1;
    /// [6.01.10] cross_entropy: Computes negative log-likelihood for one target class as logsumexp
    /// minus the target logit.
    const auto loss = cross_entropy(logits, 1);
    return std::abs(loss + std::log(p[1])) < 1e-12 &&
                   /// [6.01.08] logsumexp: Computes log(sum(exp(x))) by subtracting the maximum before
                   /// exponentiating.
                   std::abs(logsumexp(logits) - 1001. - loss) < 1e-12 &&
                   //# [6.01.11] binary_cross_entropy_with_logits: Computes binary logistic loss with max, abs and
                   //# log1p to avoid unstable explicit probabilities.
                   binary_cross_entropy_with_logits(1000, 1) < 1e-12
               ? 0
               : 1;
}
