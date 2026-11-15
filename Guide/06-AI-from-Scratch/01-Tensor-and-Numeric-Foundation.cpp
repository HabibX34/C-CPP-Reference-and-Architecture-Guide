//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.01] Tensor and Numeric Foundation
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! CPU Tensor API

//! ================================================================
//! [6.01.01] Tensor
/// Header / Library  math.hpp · guide C++20 CPU tensor kernels
///
//! Signature / Prototype
/// struct Tensor;
///
//! Core Definition
/// Owns a row-major matrix of double values with checked shape and element access.
//! Parameters and Return Value
/// Construct with positive rows and columns. Use row*columns+column only after bounds checks.
/// Allocates owned storage or throws for shape, bounds or capacity errors.
//# Complete example  Guide/Examples/cpu_tensor/main.cpp

//! ================================================================
//! [6.01.02] TensorStorage
/// Header / Library  math.hpp · guide C++20 CPU tensor kernels
///
//! Signature / Prototype
/// using TensorStorage = std::vector<double>;
///
//! Core Definition
/// A contiguous owning backing store for scalar CPU values.
//! Parameters and Return Value
/// Size it from the checked element count. Keep it unmoved and unresized while views borrow its
/// bytes.
/// Provides contiguous element access. Allocation can fail.
//# Complete example  Guide/Examples/cpu_tensor/main.cpp

//! ================================================================
//! [6.01.03] TensorShape
/// Header / Library  math.hpp · guide C++20 CPU tensor kernels
///
//! Signature / Prototype
/// struct TensorShape;
///
//! Core Definition
/// Carries rows and columns and computes a checked product. Shape and storage are validated
/// together.
//! Parameters and Return Value
/// Pass positive extents below the example's element budget.
/// Returns the element count or throws for zero, overflow or excessive size.
//# Complete example  Guide/Examples/cpu_tensor/main.cpp

//! ================================================================
//! [6.01.04] strided_view
/// Header / Library  math.hpp · guide C++20 CPU tensor kernels
///
//! Signature / Prototype
/// struct strided_view;
///
//! Core Definition
/// Maps two logical indices through explicit row and column strides over borrowed storage. A
/// transpose can be a view.
//! Parameters and Return Value
/// Supply valid extents and positive strides. Check the largest reachable index and keep the owner
/// live.
/// Returns a referenced value. Out-of-range geometry is rejected.
//# Complete example  Guide/Examples/cpu_tensor/main.cpp

//! Core Operations

//! ================================================================
//! [6.01.05] matmul
/// Header / Library  math.hpp · guide C++20 CPU tensor kernels
///
//! Signature / Prototype
/// Tensor matmul(const Tensor& a, const Tensor& b);
///
//! Core Definition
/// Computes C[i,j] = sum_k A[i,k] B[k,j] using a scalar CPU loop with row-major storage.
//! Parameters and Return Value
/// Pass A with shape M×K and B with shape K×N. Verify shapes before allocating M×N.
/// Returns the product or throws on incompatible shapes.
//# Complete example  Guide/Examples/cpu_tensor/main.cpp

//! ================================================================
//! [6.01.06] add_bias
/// Header / Library  math.hpp · guide C++20 CPU tensor kernels
///
//! Signature / Prototype
/// Tensor add_bias(const Tensor& x, std::span<const double> bias);
///
//! Core Definition
/// Broadcasts a bias vector across matrix rows. This is the affine offset in a dense layer.
//! Parameters and Return Value
/// Supply one bias per output column. The sample returns a fresh tensor.
/// Returns the biased tensor or throws on length mismatch.
//# Complete example  Guide/Examples/cpu_tensor/main.cpp

//! ================================================================
//! [6.01.07] reduce_sum
/// Header / Library  math.hpp · guide C++20 CPU tensor kernels
///
//! Signature / Prototype
/// double reduce_sum(std::span<const double> values);
///
//! Core Definition
/// Performs an ordered scalar sum of all elements. Floating-point accumulation has rounding error.
//! Parameters and Return Value
/// Pass a valid contiguous range. Use a compensated or wider reduction if the error budget requires
/// it.
/// Returns the sum and zero for an empty range.
//# Complete example  Guide/Examples/cpu_tensor/main.cpp

//! ================================================================
//! [6.01.08] logsumexp
/// Header / Library  math.hpp · guide C++20 CPU tensor kernels
///
//! Signature / Prototype
/// double logsumexp(std::span<const double> values);
///
//! Core Definition
/// Computes log(sum(exp(x))) by subtracting the maximum before exponentiating.
//! Parameters and Return Value
/// Pass a nonempty range of finite logits for this implementation.
/// Returns the stable log normalizer or throws for an invalid input range.
//# Complete example  Guide/Examples/cpu_tensor/main.cpp

//! Stable Probabilities and Loss

//! ================================================================
//! [6.01.09] softmax
/// Header / Library  math.hpp · guide C++20 CPU tensor kernels
///
//! Signature / Prototype
/// std::vector<double> softmax(std::span<const double> logits);
///
//! Core Definition
/// Converts logits to normalized probabilities using a shifted exponential.
//! Parameters and Return Value
/// Supply at least one finite logit. Select which dimension to normalize before calling.
/// Returns one probability per logit. Validate finite output before sampling.
//# Complete example  Guide/Examples/cpu_tensor/main.cpp

//! ================================================================
//! [6.01.10] cross_entropy
/// Header / Library  math.hpp · guide C++20 CPU tensor kernels
///
//! Signature / Prototype
/// double cross_entropy(std::span<const double> logits, std::size_t target);
///
//! Core Definition
/// Computes negative log-likelihood for one target class as logsumexp minus the target logit.
//! Parameters and Return Value
/// Pass finite logits and an in-range class index. Aggregate examples with a consistent mean or sum
/// policy.
/// Returns loss in nats. Invalid labels raise an exception.
//# Complete example  Guide/Examples/cpu_tensor/main.cpp

//! ================================================================
//! [6.01.11] binary_cross_entropy_with_logits
/// Header / Library  math.hpp · guide C++20 CPU tensor kernels
///
//! Signature / Prototype
/// double binary_cross_entropy_with_logits(double logit, double target);
///
//! Core Definition
/// Computes binary logistic loss with max, abs and log1p to avoid unstable explicit probabilities.
//! Parameters and Return Value
/// Pass a finite logit and a target in [0,1].
/// Returns the scalar loss or raises validation failure.
//# Complete example  Guide/Examples/cpu_tensor/main.cpp
