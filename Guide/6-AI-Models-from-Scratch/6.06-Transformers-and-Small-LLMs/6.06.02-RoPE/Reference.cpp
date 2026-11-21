//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.02] RoPE
//! ============================================================================
/// Index category: Embedding and Position
/// Header / Library: main.cpp and tape.hpp · guide C++20 decoder-only transformer

//! Signature / Prototype
/// struct RoPE;

//! Definition and cost
/// Rotates pairs of query and key features by position-dependent angles. The relative phase
/// changes with token distance.

//! Parameters, return value and failure states
/// Use even head width and matching absolute positions in prefill and decode.
/// Returns rotated variable vectors and leaves values unrotated.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_06_02
//# Complete program: Guide/6-AI-Models-from-Scratch/6.06-Transformers-and-Small-LLMs/6.06.02-RoPE/Example.cpp
