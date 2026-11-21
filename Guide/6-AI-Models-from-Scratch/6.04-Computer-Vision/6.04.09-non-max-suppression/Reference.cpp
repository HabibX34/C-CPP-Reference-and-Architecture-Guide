//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.04.09] non_max_suppression
//! ============================================================================
/// Index category: Detection and Evaluation
/// Header / Library: main.cpp and math.hpp · guide C++20 vision kernels

//! Signature / Prototype
/// std::vector<Detection> non_max_suppression(std::vector<Detection> candidates, double threshold);

//! Definition and cost
/// Greedily keeps high-score detections and suppresses overlapping candidates in the same image
/// and class.

//! Parameters, return value and failure states
/// Pass valid scores and threshold in [0,1]. Stable score ordering gives deterministic ties.
/// Returns kept detections. NMS is postprocessing and does not train a detector.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_04_09
//# Complete program: Guide/6-AI-Models-from-Scratch/6.04-Computer-Vision/6.04.09-non-max-suppression/Example.cpp
