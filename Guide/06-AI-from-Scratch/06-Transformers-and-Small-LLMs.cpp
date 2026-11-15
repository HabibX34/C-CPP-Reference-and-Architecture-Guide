//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.06] Transformers and Small LLMs
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Embedding and Position

//! ================================================================
//! [6.06.01] TokenEmbedding
/// Header / Library  main.cpp and tape.hpp · guide C++20 decoder-only transformer
///
//! Signature / Prototype
/// struct TokenEmbedding;
///
//! Core Definition
/// Gathers a trainable row from the token embedding matrix. Backpropagated gradients reach the
/// selected rows.
//! Parameters and Return Value
/// Supply a valid token ID and the weight span for the configured vocabulary and hidden width.
/// Returns one tape variable per hidden feature.
//# Complete example  Guide/Examples/transformer/main.cpp

//! ================================================================
//! [6.06.02] RoPE
/// Header / Library  main.cpp and tape.hpp · guide C++20 decoder-only transformer
///
//! Signature / Prototype
/// struct RoPE;
///
//! Core Definition
/// Rotates pairs of query and key features by position-dependent angles. The relative phase changes
/// with token distance.
//! Parameters and Return Value
/// Use even head width and matching absolute positions in prefill and decode.
/// Returns rotated variable vectors and leaves values unrotated.
//# Complete example  Guide/Examples/transformer/main.cpp

//! ================================================================
//! [6.06.03] RMSNorm
/// Header / Library  main.cpp and tape.hpp · guide C++20 decoder-only transformer
///
//! Signature / Prototype
/// struct RMSNorm;
///
//! Core Definition
/// Divides features by the square root of their mean square plus epsilon and applies a learned
/// scale.
//! Parameters and Return Value
/// Pass finite features, positive epsilon and the per-feature scale vector.
/// Returns normalized features. Accumulate reductions in adequate precision.
//# Complete example  Guide/Examples/transformer/main.cpp

//! Attention and KV Cache

//! ================================================================
//! [6.06.04] scaled_dot_product_attention
/// Header / Library  main.cpp and tape.hpp · guide C++20 decoder-only transformer
///
//! Signature / Prototype
/// Vector scaled_dot_product_attention(const Vector& q, const KVCache& kv, std::size_t query_position);
///
//! Core Definition
/// Computes masked dot scores divided by sqrt(head width), stable softmax and the weighted sum of
/// values.
//! Parameters and Return Value
/// Supply a query and consistent cached key/value shapes. Exclude positions later than the query.
/// Returns one feature vector. Empty allowed-key sets are invalid.
//# Complete example  Guide/Examples/transformer/main.cpp

//! ================================================================
//! [6.06.05] causal_mask
/// Header / Library  main.cpp and tape.hpp · guide C++20 decoder-only transformer
///
//! Signature / Prototype
/// bool causal_mask(std::size_t query, std::size_t key) noexcept;
///
//! Core Definition
/// Defines allowed attention edges with key≤query. It prevents future target information leaking
/// into training.
//! Parameters and Return Value
/// Pass indices in the same position space. Apply padding and document masks separately when
/// needed.
/// Returns true for an allowed attention position.
//# Complete example  Guide/Examples/transformer/main.cpp

//! ================================================================
//! [6.06.06] KVCache
/// Header / Library  main.cpp and tape.hpp · guide C++20 decoder-only transformer
///
//! Signature / Prototype
/// struct KVCache;
///
//! Core Definition
/// Stores per-position key and value vectors for one sequence. It avoids recomputing earlier
/// projections during incremental generation.
//! Parameters and Return Value
/// Append in token order, bound context length and reset for a new sequence. The training fixture
/// retains tape variables.
/// Returns access to cached state. Deployment caches normally store detached device tensors.
//# Complete example  Guide/Examples/transformer/main.cpp

//! Block and Model

//! ================================================================
//! [6.06.07] SwiGLU
/// Header / Library  main.cpp and tape.hpp · guide C++20 decoder-only transformer
///
//! Signature / Prototype
/// struct SwiGLU;
///
//! Core Definition
/// Computes SiLU(gate(x)) elementwise times up(x), then projects down. It introduces multiplicative
/// gating in the feed-forward block.
//! Parameters and Return Value
/// Supply compatible learned matrices and a live input vector.
/// Returns the residual-width transformed vector.
//# Complete example  Guide/Examples/transformer/main.cpp

//! ================================================================
//! [6.06.08] TransformerBlock
/// Header / Library  main.cpp and tape.hpp · guide C++20 decoder-only transformer
///
//! Signature / Prototype
/// struct TransformerBlock;
///
//! Core Definition
/// Applies pre-normalized attention and a gated feed-forward sublayer with residual connections.
//! Parameters and Return Value
/// Use one sequence cache per block and explicit weights. The lab uses one head and one block.
/// Returns transformed hidden features and advances the cache.
//# Complete example  Guide/Examples/transformer/main.cpp

//! ================================================================
//! [6.06.09] DecoderOnlyLM
/// Header / Library  main.cpp and tape.hpp · guide C++20 decoder-only transformer
///
//! Signature / Prototype
/// struct DecoderOnlyLM;
///
//! Core Definition
/// Maps tokens to logits with embeddings, a causal Transformer block, final normalization and
/// vocabulary projection.
//! Parameters and Return Value
/// Use the matching tokenizer IDs. Train on shifted next-token targets and validate on a held-out
/// sequence.
/// Returns vocabulary logits. The example trains all parameters via reverse-mode differentiation.
//# Complete example  Guide/Examples/transformer/main.cpp

//! Train, Generate and Measure

//! ================================================================
//! [6.06.10] LrSchedule
/// Header / Library  main.cpp and tape.hpp · guide C++20 decoder-only transformer
///
//! Signature / Prototype
/// struct LrSchedule;
///
//! Core Definition
/// Provides warmup followed by cosine decay for the tiny training run.
//! Parameters and Return Value
/// Pass positive total and base rate, valid warmup length and step index. Persist schedule position
/// for resume.
/// Returns a learning rate for the step.
//# Complete example  Guide/Examples/transformer/main.cpp

//! ================================================================
//! [6.06.11] generate
/// Header / Library  main.cpp and tape.hpp · guide C++20 decoder-only transformer
///
//! Signature / Prototype
/// std::vector<int> generate(const DecoderOnlyLM& model, std::span<const int> prompt, std::size_t count);
///
//! Core Definition
/// Prefills the prompt, selects tokens greedily and reuses the KV cache during decoding.
//! Parameters and Return Value
/// Pass valid prompt IDs and a count within the context budget. Add stop tokens and stochastic
/// sampling when appropriate.
/// Returns new token IDs. The same model shape and tokenizer must be used throughout.
//# Complete example  Guide/Examples/transformer/main.cpp

//! ================================================================
//! [6.06.12] ModelCheckpoint
/// Header / Library  main.cpp and tape.hpp · guide C++20 decoder-only transformer
///
//! Signature / Prototype
/// struct ModelCheckpoint;
///
//! Core Definition
/// Saves and restores the tiny transformer's flat weights with a format marker and shape count.
//! Parameters and Return Value
/// Use a controlled output path. Extend the format with architecture, tokenizer and optimizer state
/// for reproducible continuation.
/// Returns validated model weights or reports I/O/format failure.
//# Complete example  Guide/Examples/transformer/main.cpp

//! ================================================================
//! [6.06.13] TinyLlmEvaluation
/// Header / Library  main.cpp and tape.hpp · guide C++20 decoder-only transformer
///
//! Signature / Prototype
/// struct TinyLlmEvaluation;
///
//! Core Definition
/// Computes held-out mean next-token cross-entropy and perplexity under the causal model.
//! Parameters and Return Value
/// Supply a held-out sequence with at least two IDs. Report tokenizer and dataset split with the
/// metric.
/// Returns loss and perplexity. It measures the fixture task, not broad language quality.
//# Complete example  Guide/Examples/transformer/main.cpp
