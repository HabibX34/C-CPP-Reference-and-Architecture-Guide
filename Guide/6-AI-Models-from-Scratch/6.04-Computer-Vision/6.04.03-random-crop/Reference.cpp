//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.04.03] random_crop
//! ============================================================================
/// Index category: Data and Layout
/// Header / Library: main.cpp and math.hpp · guide C++20 vision kernels

//! Signature / Prototype
/// Tensor random_crop(const Tensor& image, std::size_t h, std::size_t w, std::mt19937& rng);

//! Definition and cost
/// Samples a valid upper-left coordinate and copies a crop. This is a simple spatial
/// augmentation.

//! Parameters, return value and failure states
/// Pass nonzero extents within the image and a seeded generator. Translate boxes alongside pixels
/// for detection datasets.
/// Returns the crop or throws on shape mismatch.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_04_03
//# Complete program: Guide/6-AI-Models-from-Scratch/6.04-Computer-Vision/6.04.03-random-crop/Example.cpp
