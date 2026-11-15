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

#include "math.hpp"
#include <array>

int main() {
    Tensor a(2, 3), b(3, 2);
    a.data = {1, 2, 3, 4, 5, 6};
    b.data = {1, 0, 0, 1, 1, 1};
    const strided_view transpose{a.data, {3, 2}, 1, 3};
    if (transpose(2, 1) != 6)
        return 1;
    const auto c = add_bias(matmul(a, b), std::array{1., -1.});
    if (c.data != TensorStorage{5, 4, 11, 10})
        return 1;
    constexpr std::array logits{1000., 1001.};
    const auto p = softmax(logits);
    if (std::abs(reduce_sum(p) - 1) > 1e-12)
        return 1;
    const auto loss = cross_entropy(logits, 1);
    return std::abs(loss + std::log(p[1])) < 1e-12 &&
                   std::abs(logsumexp(logits) - 1001. - loss) < 1e-12 &&
                   binary_cross_entropy_with_logits(1000, 1) < 1e-12
               ? 0
               : 1;
}
