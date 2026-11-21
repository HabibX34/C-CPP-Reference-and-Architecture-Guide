//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.03.02] LogisticRegression
//! ============================================================================
/// Index category: Regression and Classification
/// Header / Library: main.cpp and tape.hpp · guide C++20 model definitions

//! Signature / Prototype
/// struct LogisticRegression;

//! Definition and cost
/// Produces binary logits through an affine model and fits them with logistic loss.

//! Parameters, return value and failure states
/// Use labels 0 or 1 and finite feature values. Apply a decision threshold only when computing a
/// class result.
/// Returns a score or classification according to the call. Its probability estimate requires a
/// sigmoid.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_03_02
//# Complete program: Guide/6-AI-Models-from-Scratch/6.03-Linear-Models-and-Deep-Networks/6.03.02-LogisticRegression/Example.cpp
