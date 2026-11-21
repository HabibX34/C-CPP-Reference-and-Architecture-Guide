//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.01.08] GemmShape
//! ============================================================================
/// Index category: Buffer Layout and Scheduling
/// Header / Library: main.cpp · guide C++20 backend contracts

//! Signature / Prototype
/// struct GemmShape;

//! Definition and cost
/// Defines M output rows, N output columns and K shared terms. It checks products against
/// allocation limits.

//! Parameters, return value and failure states
/// Pass positive extents. State row-major layout and element sizes explicitly.
/// Returns checked element counts or throws.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_01_08
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.01-GPU-Execution-and-Memory/7.01.08-GemmShape/Example.cpp
