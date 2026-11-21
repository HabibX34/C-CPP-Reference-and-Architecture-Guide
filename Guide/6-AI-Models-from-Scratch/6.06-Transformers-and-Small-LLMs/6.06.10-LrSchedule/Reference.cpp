//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.10] LrSchedule
//! ============================================================================
/// Index category: Train, Generate and Measure
/// Header / Library: main.cpp and tape.hpp · guide C++20 decoder-only transformer

//! Signature / Prototype
/// struct LrSchedule;

//! Definition and cost
/// Provides warmup followed by cosine decay for the tiny training run.

//! Parameters, return value and failure states
/// Pass positive total and base rate, valid warmup length and step index. Persist schedule
/// position for resume.
/// Returns a learning rate for the step.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_06_10
//# Complete program: Guide/6-AI-Models-from-Scratch/6.06-Transformers-and-Small-LLMs/6.06.10-LrSchedule/Example.cpp
