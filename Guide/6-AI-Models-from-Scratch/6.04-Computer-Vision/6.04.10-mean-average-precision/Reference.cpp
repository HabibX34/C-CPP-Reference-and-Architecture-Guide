//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.04.10] mean_average_precision
//! ============================================================================
/// Index category: Detection and Evaluation
/// Header / Library: main.cpp and math.hpp · guide C++20 vision kernels

//! Signature / Prototype
/// double mean_average_precision(std::vector<Detection> predictions, const std::vector<Detection>& truth, double threshold);

//! Definition and cost
/// Computes per-class AP from ranked one-to-one matches, then averages classes with ground truth.
/// The lab uses one IoU threshold.

//! Parameters, return value and failure states
/// Use a declared matching rule and split. COCO-style reporting additionally averages multiple
/// IoU thresholds and uses its specified recall grid.
/// Returns mAP for the stated protocol. An empty ground-truth set is rejected.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_04_10
//# Complete program: Guide/6-AI-Models-from-Scratch/6.04-Computer-Vision/6.04.10-mean-average-precision/Example.cpp
