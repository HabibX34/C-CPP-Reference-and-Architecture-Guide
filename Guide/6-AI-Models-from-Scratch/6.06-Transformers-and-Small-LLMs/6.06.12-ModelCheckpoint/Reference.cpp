//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.12] ModelCheckpoint
//! ============================================================================
/// Index category: Train, Generate and Measure
/// Header / Library: main.cpp and tape.hpp · guide C++20 decoder-only transformer

//! Signature / Prototype
/// struct ModelCheckpoint;

//! Definition and cost
/// Saves and restores the tiny transformer's flat weights with a format marker and shape count.

//! Parameters, return value and failure states
/// Use a controlled output path. Extend the format with architecture, tokenizer and optimizer
/// state for reproducible continuation.
/// Returns validated model weights or reports I/O/format failure.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_06_12
//# Complete program: Guide/6-AI-Models-from-Scratch/6.06-Transformers-and-Small-LLMs/6.06.12-ModelCheckpoint/Example.cpp
