//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.05] causal_mask
//! ============================================================================
/// Index category: Attention and KV Cache
/// Header / Library: main.cpp and tape.hpp · guide C++20 decoder-only transformer

//! Signature / Prototype
/// bool causal_mask(std::size_t query, std::size_t key) noexcept;

//! Definition and cost
/// Defines allowed attention edges with key≤query. It prevents future target information leaking
/// into training.

//! Parameters, return value and failure states
/// Pass indices in the same position space. Apply padding and document masks separately when
/// needed.
/// Returns true for an allowed attention position.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_06_05
//# Complete program: Guide/6-AI-Models-from-Scratch/6.06-Transformers-and-Small-LLMs/6.06.05-causal-mask/Example.cpp
