//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.06] KVCache
//! ============================================================================
/// Index category: Attention and KV Cache
/// Header / Library: main.cpp and tape.hpp · guide C++20 decoder-only transformer

//! Signature / Prototype
/// struct KVCache;

//! Definition and cost
/// Stores per-position key and value vectors for one sequence. It avoids recomputing earlier
/// projections during incremental generation.

//! Parameters, return value and failure states
/// Append in token order, bound context length and reset for a new sequence. The training fixture
/// retains tape variables.
/// Returns access to cached state. Deployment caches normally store detached device tensors.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_06_06
//# Complete program: Guide/6-AI-Models-from-Scratch/6.06-Transformers-and-Small-LLMs/6.06.06-KVCache/Example.cpp
