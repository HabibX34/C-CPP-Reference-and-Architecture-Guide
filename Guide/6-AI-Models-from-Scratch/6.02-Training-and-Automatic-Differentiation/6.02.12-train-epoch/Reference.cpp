//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.02.12] train_epoch
//! ============================================================================
/// Index category: Training Loop and Splits
/// Header / Library: tape.hpp and main.cpp · guide C++20 training

//! Signature / Prototype
/// double train_epoch(std::vector<double>& w, std::span<const Point> data, BatchIterator batches, double rate);

//! Definition and cost
/// Loops over training batches, constructs a tape per batch and updates the model from mean loss.

//! Parameters, return value and failure states
/// Supply training rows, weights, deterministic order and learning rate. Check validation
/// separately.
/// Returns the mean observed training loss across rows. Mutates parameters.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_02_12
//# Complete program: Guide/6-AI-Models-from-Scratch/6.02-Training-and-Automatic-Differentiation/6.02.12-train-epoch/Example.cpp
