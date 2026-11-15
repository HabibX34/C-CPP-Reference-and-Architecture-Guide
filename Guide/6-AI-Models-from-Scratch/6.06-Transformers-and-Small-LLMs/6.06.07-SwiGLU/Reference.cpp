//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.07] SwiGLU
//! ============================================================================
/// Index category: Block and Model
/// Header / Library: main.cpp and tape.hpp · guide C++20 decoder-only transformer

//! Signature / Prototype
/// struct SwiGLU;

//! Definition and cost
/// Computes SiLU(gate(x)) elementwise times up(x), then projects down. It introduces
/// multiplicative gating in the feed-forward block.

//! Parameters, return value and failure states
/// Supply compatible learned matrices and a live input vector.
/// Returns the residual-width transformed vector.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_06_07
//# Complete program: Guide/6-AI-Models-from-Scratch/6.06-Transformers-and-Small-LLMs/6.06.07-SwiGLU/Example.cpp
