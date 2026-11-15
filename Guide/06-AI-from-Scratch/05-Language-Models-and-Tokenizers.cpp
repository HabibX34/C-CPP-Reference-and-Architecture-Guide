//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.05] Language Models and Tokenizers
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Corpus and Baseline

//! ================================================================
//! [6.05.01] CorpusSplit
/// Header / Library  main.cpp · guide C++20 tokenizer and baseline model
///
//! Signature / Prototype
/// struct CorpusSplit;
///
//! Core Definition
/// Separates training and evaluation documents before token statistics are fitted.
//! Parameters and Return Value
/// Split by document, source or time to avoid near-duplicate leakage. Preserve a deterministic
/// manifest.
/// Returns independent owned strings for the fixture.
//# Complete example  Guide/Examples/language/main.cpp

//! ================================================================
//! [6.05.02] NGramLM
/// Header / Library  main.cpp · guide C++20 tokenizer and baseline model
///
//! Signature / Prototype
/// class NGramLM;
///
//! Core Definition
/// Counts adjacent token pairs and uses add-one smoothing to produce a conditional distribution.
//! Parameters and Return Value
/// Train with a fixed tokenizer vocabulary. Keep document boundary handling explicit.
/// Returns positive probabilities for in-vocabulary continuations. Unseen contexts use smoothing.
//# Complete example  Guide/Examples/language/main.cpp

//! ================================================================
//! [6.05.03] perplexity
/// Header / Library  main.cpp · guide C++20 tokenizer and baseline model
///
//! Signature / Prototype
/// double perplexity(const NGramLM& model, std::span<const int> tokens);
///
//! Core Definition
/// Exponentiates mean next-token negative log-likelihood. Tokenization affects the scale.
//! Parameters and Return Value
/// Supply at least two held-out tokens and the same vocabulary as training.
/// Returns a positive metric. Compare models under compatible tokenization and evaluation
/// conditions.
//# Complete example  Guide/Examples/language/main.cpp

//! Subword Tokenization

//! ================================================================
//! [6.05.04] BpeTrainer
/// Header / Library  main.cpp · guide C++20 tokenizer and baseline model
///
//! Signature / Prototype
/// struct BpeTrainer;
///
//! Core Definition
/// Repeatedly merges a frequent adjacent pair over a byte corpus using deterministic tie breaking.
//! Parameters and Return Value
/// Pass training bytes and a bounded number of merge steps. Keep learned merge ranks with the
/// model.
/// Returns a tokenizer with reversible merge metadata.
//# Complete example  Guide/Examples/language/main.cpp

//! ================================================================
//! [6.05.05] BpeTokenizer
/// Header / Library  main.cpp · guide C++20 tokenizer and baseline model
///
//! Signature / Prototype
/// class BpeTokenizer;
///
//! Core Definition
/// Owns merge order and token byte spellings. The base vocabulary contains all byte values.
//! Parameters and Return Value
/// Use the same version during training, validation and generation. Keep ID order stable.
/// Provides reversible text/ID conversion for supported data.
//# Complete example  Guide/Examples/language/main.cpp

//! ================================================================
//! [6.05.06] encode
/// Header / Library  main.cpp · guide C++20 tokenizer and baseline model
///
//! Signature / Prototype
/// std::vector<int> BpeTokenizer::encode(std::string_view text) const;
///
//! Core Definition
/// Maps bytes to base IDs and applies learned merges in rank order.
//! Parameters and Return Value
/// Pass raw bytes. Normalize Unicode outside the tokenizer only under an explicit corpus policy.
/// Returns token IDs. Bound corpus chunks and tokenizer size before processing untrusted data.
//# Complete example  Guide/Examples/language/main.cpp

//! ================================================================
//! [6.05.07] decode
/// Header / Library  main.cpp · guide C++20 tokenizer and baseline model
///
//! Signature / Prototype
/// std::string BpeTokenizer::decode(std::span<const int> tokens) const;
///
//! Core Definition
/// Concatenates byte spellings for token IDs. Output is a byte string.
//! Parameters and Return Value
/// Pass IDs within the trained vocabulary. Decode complete sequences before validating text
/// encoding.
/// Returns reconstructed bytes or throws on an invalid token.
//# Complete example  Guide/Examples/language/main.cpp

//! Sequences and Decoding

//! ================================================================
//! [6.05.08] CausalBatch
/// Header / Library  main.cpp · guide C++20 tokenizer and baseline model
///
//! Signature / Prototype
/// struct CausalBatch;
///
//! Core Definition
/// Forms aligned input and one-position-shifted next-token targets from a sequence.
//! Parameters and Return Value
/// Provide at least two token IDs. Mask document boundaries or pack with separators in larger
/// datasets.
/// Returns equally sized inputs and targets.
//# Complete example  Guide/Examples/language/main.cpp

//! ================================================================
//! [6.05.09] temperature_sample
/// Header / Library  main.cpp · guide C++20 tokenizer and baseline model
///
//! Signature / Prototype
/// int temperature_sample(std::span<const double> logits, double temperature, std::mt19937& rng);
///
//! Core Definition
/// Samples from the exponential distribution after temperature scaling.
//! Parameters and Return Value
/// Use finite logits, a positive temperature and seeded RNG. Use separate greedy logic for
/// temperature zero.
/// Returns a vocabulary index.
//# Complete example  Guide/Examples/language/main.cpp

//! ================================================================
//! [6.05.10] top_k_sample
/// Header / Library  main.cpp · guide C++20 tokenizer and baseline model
///
//! Signature / Prototype
/// int top_k_sample(std::span<const double> logits, std::size_t k, std::mt19937& rng);
///
//! Core Definition
/// Selects the k highest-logit candidates and samples from their renormalized weights.
//! Parameters and Return Value
/// Require 1≤k≤vocabulary size. Use a stable tie policy.
/// Returns an index among the selected candidates.
//# Complete example  Guide/Examples/language/main.cpp

//! ================================================================
//! [6.05.11] top_p_sample
/// Header / Library  main.cpp · guide C++20 tokenizer and baseline model
///
//! Signature / Prototype
/// int top_p_sample(std::span<const double> logits, double p, std::mt19937& rng);
///
//! Core Definition
/// Sorts by probability and retains the smallest ranked prefix meeting cumulative probability p,
/// then samples from it.
//! Parameters and Return Value
/// Provide 0<p≤1 and at least one finite logit.
/// Returns a retained vocabulary index.
//# Complete example  Guide/Examples/language/main.cpp
