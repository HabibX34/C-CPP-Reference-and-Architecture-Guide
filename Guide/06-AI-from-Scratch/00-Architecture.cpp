//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! AI Models from Scratch
//! ============================================================================
/// Architecture notes and reading order
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Build a Model from the Scalar Reference
/// Start with a shape contract and a numerical reference. Store matrices row-major and write the
/// index calculation before optimizing. For C = A×B, C[i,j] sums A[i,k] B[k,j] across k. Compare
/// asymmetric dimensions and check an invalid shape. For class logits, subtract the maximum before
/// exponentiation. Cross-entropy is the log normalizer minus the target logit. Track the reduction
/// axis and mean versus sum consistently.
///
/// Train a linear model to check data loading, gradient scale, loss curves and checkpoint restore.
/// Reverse-mode autodiff stores local derivatives and accumulates a node's adjoint into every
/// parent. Check analytic gradients against centered finite differences on a fixed input. Then add
/// logistic loss, dense layers and nonlinearities. The MLP fixture solves XOR. Compare training and
/// held-out metrics before scaling. Checkpoint optimizer state, scheduler position, tokenizer, RNG
/// state and data manifest for a resumable production run.
///

//! Vision and Language
/// The vision fixture trains a single-channel convolution, activation, pooling and affine
/// classifier. Store argmax positions so the backward pass routes the pooled gradient correctly.
/// For real datasets, freeze preprocessing from training, apply geometric transforms consistently
/// to pixels and labels, and split by source before augmenting. The detection example defines
/// ranked matching, IoU threshold and class averaging explicitly. Match the benchmark's exact
/// definition when reporting results.
///
/// For text, split documents before fitting BPE, reserve special IDs intentionally, and preserve
/// the merge order with the model. Build a smoothed n-gram baseline, then form next-token targets
/// by shifting the sequence. The tiny Transformer uses learned embeddings, pre-normalization, one
/// causal attention head with RoPE, a gated feed-forward sublayer and a vocabulary head. Its
/// training computes a loss over every shifted target and propagates through the attention and
/// projection weights. Generation reuses prior K/V and advances one position at a time.
///
/// The toy training verifies mechanics on a four-token synthetic corpus. Moving to useful language
/// generation requires a licensed dataset, deduplication, tokenization analysis, evaluation splits,
/// a memory and compute budget, batched kernels, a reproducible checkpoint format and measurement
/// at increasing scale. Track validation NLL and tokenization when comparing perplexity across
/// runs.
///
/// Original Transformer attention paper
/// https://arxiv.org/abs/1706.03762
/// Rotary position embedding paper
/// https://arxiv.org/abs/2104.09864
/// RMS normalization paper
/// https://arxiv.org/abs/1910.07467
/// Decoupled weight decay paper
/// https://arxiv.org/abs/1711.05101
