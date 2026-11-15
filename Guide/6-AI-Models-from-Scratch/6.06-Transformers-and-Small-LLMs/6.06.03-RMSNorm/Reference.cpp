//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.03] RMSNorm
//! ============================================================================
/// Index category: Embedding and Position
/// Header / Library: main.cpp and tape.hpp · guide C++20 decoder-only transformer

//! Signature / Prototype
/// struct RMSNorm;

//! Definition and cost
/// Divides features by the square root of their mean square plus epsilon and applies a learned
/// scale.

//! Parameters, return value and failure states
/// Pass finite features, positive epsilon and the per-feature scale vector.
/// Returns normalized features. Accumulate reductions in adequate precision.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_06_03
//# Complete program: Guide/6-AI-Models-from-Scratch/6.06-Transformers-and-Small-LLMs/6.06.03-RMSNorm/Example.cpp
