//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02] Training and Automatic Differentiation
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Reverse Mode Tape

//! ================================================================
//! [6.02.01] Variable
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// struct Variable;
///
//! Core Definition
/// A scalar reference into one tape generation. It carries a node ID and an owning-tape pointer
/// without owning storage.
//! Parameters and Return Value
/// Use variables from the same live tape in an expression. Build a fresh tape for another
/// independent batch.
/// Exposes primal and gradient values. Invalid IDs and cross-tape operands raise errors.
//# Complete example  Guide/Examples/autodiff/main.cpp

//! ================================================================
//! [6.02.02] Tape
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// class Tape;
///
//! Core Definition
/// Stores scalar primal values, local derivative edges and accumulated adjoints in creation order.
//! Parameters and Return Value
/// Create leaves and apply differentiable operators. Keep the tape alive until all variables and
/// gradient consumers finish.
/// Returns a node handle. Nonfinite values and inconsistent ownership are rejected.
//# Complete example  Guide/Examples/autodiff/main.cpp

//! ================================================================
//! [6.02.03] backward
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// void Tape::backward(Variable output);
///
//! Core Definition
/// Seeds the output adjoint with one and traverses nodes in reverse topological order, accumulating
/// chain-rule contributions.
//! Parameters and Return Value
/// Pass a scalar output belonging to the tape. Read trainable leaf gradients after the pass.
/// Returns void. A new pass resets adjoints before propagation.
//# Complete example  Guide/Examples/autodiff/main.cpp

//! ================================================================
//! [6.02.04] zero_grad
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// void Tape::zero_grad() noexcept;
///
//! Core Definition
/// Resets accumulated adjoints without changing primals or graph edges.
//! Parameters and Return Value
/// Call before an independent accumulation phase, or rely on backward's reset in this lab.
/// Returns void. Variable references remain valid.
//# Complete example  Guide/Examples/autodiff/main.cpp

//! Gradient Validation

//! ================================================================
//! [6.02.05] finite_difference_gradient
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// std::vector<double> finite_difference_gradient(const Objective& fn, std::vector<double> x, double h);
///
//! Core Definition
/// Approximates derivatives by centered perturbations of each parameter. It requires two forward
/// evaluations per scalar parameter.
//! Parameters and Return Value
/// Use a deterministic differentiable fixture and positive step size. Keep noise and
/// discontinuities out of the test.
/// Returns the approximate gradient. Choose a step and tolerance appropriate to numerical
/// conditioning.
//# Complete example  Guide/Examples/autodiff/main.cpp

//! ================================================================
//! [6.02.06] gradient_check
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// bool gradient_check(std::span<const double> analytic, std::span<const double> numerical, double tolerance);
///
//! Core Definition
/// Compares gradients using an absolute-plus-relative tolerance. It detects local derivative and
/// indexing errors.
//! Parameters and Return Value
/// Supply equal-length finite vectors and a positive tolerance.
/// Returns true only when all components agree within the tolerance.
//# Complete example  Guide/Examples/autodiff/main.cpp

//! Optimization

//! ================================================================
//! [6.02.07] sgd_step
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// void sgd_step(std::span<double> weights, std::span<const double> grad, double lr);
///
//! Core Definition
/// Applies parameter -= learning_rate × gradient.
//! Parameters and Return Value
/// Pass compatible ranges and a positive learning rate. Clear or recompute gradients at each
/// intended step.
/// Mutates weights. Invalid shapes or nonfinite gradients are rejected before updates.
//# Complete example  Guide/Examples/autodiff/main.cpp

//! ================================================================
//! [6.02.08] momentum_step
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// void momentum_step(std::span<double> weights, std::span<double> velocity, std::span<const double> grad, double lr, double beta);
///
//! Core Definition
/// Accumulates an exponential velocity and steps weights with it. This example uses velocity =
/// beta*velocity + gradient.
//! Parameters and Return Value
/// Supply persistent velocity initialized to zero, beta in [0,1) and matching parameters.
/// Mutates velocity and weights. State length must stay compatible across steps.
//# Complete example  Guide/Examples/autodiff/main.cpp

//! ================================================================
//! [6.02.09] adamw_step
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// void adamw_step(std::span<double> weights, std::span<const double> grad, AdamState& state, double lr, double decay);
///
//! Core Definition
/// Applies bias-corrected moment estimates and decoupled weight decay. Step number participates in
/// bias correction.
//! Parameters and Return Value
/// Provide persistent first and second moments, positive learning rate and nonnegative decay.
/// Decide which parameters receive decay.
/// Updates weights and state. Checkpoint both for a faithful resume.
//# Complete example  Guide/Examples/autodiff/main.cpp

//! ================================================================
//! [6.02.10] clip_grad_norm
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// double clip_grad_norm(std::span<double> gradients, double limit);
///
//! Core Definition
/// Computes a stable L2 norm and rescales the whole vector only if it exceeds the cap.
//! Parameters and Return Value
/// Supply finite gradients and a positive cap. Clip before the optimizer update.
/// Returns the original norm and mutates gradients if required.
//# Complete example  Guide/Examples/autodiff/main.cpp

//! Training Loop and Splits

//! ================================================================
//! [6.02.11] BatchIterator
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// struct BatchIterator;
///
//! Core Definition
/// Builds a seeded order over training-example indices and yields bounded batches.
//! Parameters and Return Value
/// Use a seed derived from the run and epoch. Fit preprocessing only on training data.
/// Produces index spans borrowing the owned permutation. The final batch may be short.
//# Complete example  Guide/Examples/autodiff/main.cpp

//! ================================================================
//! [6.02.12] train_epoch
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// double train_epoch(std::vector<double>& w, std::span<const Point> data, BatchIterator batches, double rate);
///
//! Core Definition
/// Loops over training batches, constructs a tape per batch and updates the model from mean loss.
//! Parameters and Return Value
/// Supply training rows, weights, deterministic order and learning rate. Check validation
/// separately.
/// Returns the mean observed training loss across rows. Mutates parameters.
//# Complete example  Guide/Examples/autodiff/main.cpp

//! ================================================================
//! [6.02.13] evaluate
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// double evaluate(std::span<const double> w, std::span<const Point> rows);
///
//! Core Definition
/// Computes mean squared prediction error without mutating weights.
//! Parameters and Return Value
/// Use held-out rows and the same input units as training. Keep preprocessing parameters frozen.
/// Returns a scalar metric. An empty evaluation set is invalid.
//# Complete example  Guide/Examples/autodiff/main.cpp

//! ================================================================
//! [6.02.14] Checkpoint
/// Header / Library  tape.hpp and main.cpp · guide C++20 training
///
//! Signature / Prototype
/// struct Checkpoint;
///
//! Core Definition
/// Serializes a versioned finite parameter vector and validates it on read. The example persists
/// weights for an SGD fixture.
//! Parameters and Return Value
/// Use a controlled scratch path and expected count. Include optimizer and RNG state for resumable
/// stochastic training.
/// Returns restored weights or reports format, truncation and I/O errors.
//# Complete example  Guide/Examples/autodiff/main.cpp
