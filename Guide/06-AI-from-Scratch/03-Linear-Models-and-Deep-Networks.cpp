//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.03] Linear Models and Deep Networks
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Regression and Classification

//! ================================================================
//! [6.03.01] LinearRegression
/// Header / Library  main.cpp and tape.hpp · guide C++20 model definitions
///
//! Signature / Prototype
/// struct LinearRegression;
///
//! Core Definition
/// Predicts a continuous value with a scalar affine model and trains by squared error.
//! Parameters and Return Value
/// Provide paired numeric inputs and targets and a stable learning rate. Scale features when
/// magnitudes differ.
/// Returns predictions. A trained fixture should reduce held-out squared error.
//# Complete example  Guide/Examples/dense_models/main.cpp

//! ================================================================
//! [6.03.02] LogisticRegression
/// Header / Library  main.cpp and tape.hpp · guide C++20 model definitions
///
//! Signature / Prototype
/// struct LogisticRegression;
///
//! Core Definition
/// Produces binary logits through an affine model and fits them with logistic loss.
//! Parameters and Return Value
/// Use labels 0 or 1 and finite feature values. Apply a decision threshold only when computing a
/// class result.
/// Returns a score or classification according to the call. Its probability estimate requires a
/// sigmoid.
//# Complete example  Guide/Examples/dense_models/main.cpp

//! ================================================================
//! [6.03.03] Linear
/// Header / Library  main.cpp and tape.hpp · guide C++20 model definitions
///
//! Signature / Prototype
/// struct Linear;
///
//! Core Definition
/// Holds dense layer dimensions and a flat parameter offset for weights and biases. It applies an
/// affine transform.
//! Parameters and Return Value
/// Provide compatible input features and tape-backed parameters. Document matrix orientation.
/// Returns one variable per output dimension.
//# Complete example  Guide/Examples/dense_models/main.cpp

//! Dense Layers and Activations

//! ================================================================
//! [6.03.04] ReLU
/// Header / Library  main.cpp and tape.hpp · guide C++20 model definitions
///
//! Signature / Prototype
/// Variable ReLU(Variable x);
///
//! Core Definition
/// Returns x for positive input and zero otherwise. The example selects zero derivative at the
/// boundary.
//! Parameters and Return Value
/// Pass a live tape variable. Gradient checks should avoid the kink.
/// Returns a tape variable. Inactive units contribute zero gradient.
//# Complete example  Guide/Examples/dense_models/main.cpp

//! ================================================================
//! [6.03.05] GELU
/// Header / Library  main.cpp and tape.hpp · guide C++20 model definitions
///
//! Signature / Prototype
/// Variable GELU(Variable x);
///
//! Core Definition
/// Applies a smooth Gaussian error linear unit using the standard tanh approximation.
//! Parameters and Return Value
/// Pass a finite live scalar. The same forward approximation defines the derivative path.
/// Returns a differentiable tape variable.
//# Complete example  Guide/Examples/dense_models/main.cpp

//! ================================================================
//! [6.03.06] Dropout
/// Header / Library  main.cpp and tape.hpp · guide C++20 model definitions
///
//! Signature / Prototype
/// struct Dropout;
///
//! Core Definition
/// Applies an inverted Bernoulli mask during training and leaves inference values unchanged.
//! Parameters and Return Value
/// Provide probability in [0,1), a seeded generator and an explicit training flag.
/// Returns a tape variable. Training survivors scale by 1/(1-p).
//# Complete example  Guide/Examples/dense_models/main.cpp

//! ================================================================
//! [6.03.07] MLP
/// Header / Library  main.cpp and tape.hpp · guide C++20 model definitions
///
//! Signature / Prototype
/// struct MLP;
///
//! Core Definition
/// Composes dense layers and nonlinearities to learn a nonlinear decision boundary. The lab uses
/// XOR.
//! Parameters and Return Value
/// Initialize weights, compute logits and backpropagate the mean binary loss. Hold out evaluation
/// conditions before increasing scale.
/// Returns logits. All trainable parameters receive gradients through the tape.
//# Complete example  Guide/Examples/dense_models/main.cpp

//! Diagnostics and Metrics

//! ================================================================
//! [6.03.08] mean_squared_error
/// Header / Library  main.cpp and tape.hpp · guide C++20 model definitions
///
//! Signature / Prototype
/// double mean_squared_error(std::span<const double> prediction, std::span<const double> target);
///
//! Core Definition
/// Averages squared residuals in the regression target's units squared.
//! Parameters and Return Value
/// Pass equal-size nonempty arrays with consistent units.
/// Returns the mean squared error or throws for shape mismatch.
//# Complete example  Guide/Examples/dense_models/main.cpp

//! ================================================================
//! [6.03.09] classification_accuracy
/// Header / Library  main.cpp and tape.hpp · guide C++20 model definitions
///
//! Signature / Prototype
/// double classification_accuracy(std::span<const int> prediction, std::span<const int> target);
///
//! Core Definition
/// Measures the fraction of identical predicted and true classes. Class imbalance can obscure
/// failure modes.
//! Parameters and Return Value
/// Supply aligned nonempty labels. Use confusion counts for per-class inspection.
/// Returns a fraction in [0,1].
//# Complete example  Guide/Examples/dense_models/main.cpp

//! ================================================================
//! [6.03.10] confusion_matrix
/// Header / Library  main.cpp and tape.hpp · guide C++20 model definitions
///
//! Signature / Prototype
/// std::array<int, 4> confusion_matrix(std::span<const int> prediction, std::span<const int> target);
///
//! Core Definition
/// Counts binary labels in truth-major order [TN, FP, FN, TP].
//! Parameters and Return Value
/// Pass aligned binary labels. Reject out-of-domain values.
/// Returns four counts. Use the denominators appropriate to the metric.
//# Complete example  Guide/Examples/dense_models/main.cpp
