//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.08] TransformerBlock
//! ============================================================================
/// Index category: Block and Model
/// Header / Library: main.cpp and tape.hpp · guide C++20 decoder-only transformer

//! Signature / Prototype
/// struct TransformerBlock;

//! Definition and cost
/// Applies pre-normalized attention and a gated feed-forward sublayer with residual connections.

//! Parameters, return value and failure states
/// Use one sequence cache per block and explicit weights. The lab uses one head and one block.
/// Returns transformed hidden features and advances the cache.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_06_08
//# Complete program: Guide/6-AI-Models-from-Scratch/6.06-Transformers-and-Small-LLMs/6.06.08-TransformerBlock/Example.cpp
