//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06.04] scaled_dot_product_attention
//! ============================================================================
/// Index category: Attention and KV Cache
/// Header / Library: main.cpp and tape.hpp · guide C++20 decoder-only transformer

//! Signature / Prototype
/// Vector scaled_dot_product_attention(const Vector& q, const KVCache& kv, std::size_t query_position);

//! Definition and cost
/// Computes masked dot scores divided by sqrt(head width), stable softmax and the weighted sum of
/// values.

//! Parameters, return value and failure states
/// Supply a query and consistent cached key/value shapes. Exclude positions later than the query.
/// Returns one feature vector. Empty allowed-key sets are invalid.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_6_06_04
//# Complete program: Guide/6-AI-Models-from-Scratch/6.06-Transformers-and-Small-LLMs/6.06.04-scaled-dot-product-attention/Example.cpp
