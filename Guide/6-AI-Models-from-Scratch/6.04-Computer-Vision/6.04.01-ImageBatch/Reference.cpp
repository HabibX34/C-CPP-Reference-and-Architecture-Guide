//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.04.01] ImageBatch
//! ============================================================================
/// Index category: Data and Layout
/// Header / Library: main.cpp and math.hpp · guide C++20 vision kernels

//! Signature / Prototype
/// struct ImageBatch;

//! Definition and cost
/// Holds grayscale image tensors and their aligned labels in the example. Images have explicit
/// height and width.

//! Parameters, return value and failure states
/// Keep labels aligned during split, shuffle and augmentation. Add channels and layout metadata
/// for color input.
/// Provides owned image storage. Inconsistent shapes or labels fail validation.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_04_01
//# Complete program: Guide/6-AI-Models-from-Scratch/6.04-Computer-Vision/6.04.01-ImageBatch/Example.cpp
