//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02] llama cpp Native Model and Context
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Backend and Defaults

//! ================================================================
//! [5.02.01] llama_backend_init
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// void llama_backend_init(void);
///
//! Core Definition
/// Initializes backend support used by the process-wide llama runtime.
//! Parameters and Return Value
/// Call before model and context creation. Keep global init/cleanup outside per-token work.
/// Returns void. Backend-specific load failures surface through subsequent operations.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.02] llama_backend_free
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// void llama_backend_free(void);
///
//! Core Definition
/// Shuts down backend state after inference objects are released.
//! Parameters and Return Value
/// Call after all contexts, models and samplers have finished.
/// Returns void.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.03] llama_model_default_params
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// struct llama_model_params llama_model_default_params(void);
///
//! Core Definition
/// Returns a default model-loading configuration. It includes device/offload and file-loading
/// policy fields.
//! Parameters and Return Value
/// Take the returned value and set required fields explicitly. In the example n_gpu_layers is zero
/// for CPU reference execution.
/// Returns the parameter structure by value. Field availability depends on the pinned header.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! Model and Vocabulary

//! ================================================================
//! [5.02.04] llama_model_load_from_file
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// struct llama_model* llama_model_load_from_file(const char* path_model, struct llama_model_params params);
///
//! Core Definition
/// Loads or maps a GGUF model and initializes its tensors under the configured backend policy.
//! Parameters and Return Value
/// Pass a path encoded as required by the build and a valid configuration. Check model provenance
/// and available memory.
/// Returns an owning model pointer or null.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.05] llama_model_get_vocab
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// const struct llama_vocab* llama_model_get_vocab(const struct llama_model* model);
///
//! Core Definition
/// Borrows the vocabulary and tokenizer metadata from a loaded model.
//! Parameters and Return Value
/// Pass a live model and keep it alive during tokenization, sampling and detokenization.
/// Returns a borrowed vocabulary pointer.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.06] llama_model_free
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// void llama_model_free(struct llama_model* model);
///
//! Core Definition
/// Releases the model and model-owned resources.
//! Parameters and Return Value
/// Destroy dependent contexts first. Release the model exactly once.
/// Returns void. The vocabulary and other borrowed model pointers are invalid afterward.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! Context Lifecycle

//! ================================================================
//! [5.02.07] llama_context_default_params
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// struct llama_context_params llama_context_default_params(void);
///
//! Core Definition
/// Returns default context configuration, including batching and memory policy.
//! Parameters and Return Value
/// Set context length, batch length and applicable thread/device configuration for the selected
/// workload.
/// Returns a structure by value. Defaults are release-specific.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.08] llama_init_from_model
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// struct llama_context* llama_init_from_model(struct llama_model* model, struct llama_context_params params);
///
//! Core Definition
/// Creates an inference context using a live model. A context holds mutable evaluation and sequence
/// state.
//! Parameters and Return Value
/// Pass the model and validated limits. Use separate contexts or explicit serialization for
/// independent concurrent work.
/// Returns an owning context or null.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.09] llama_free
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// void llama_free(struct llama_context* ctx);
///
//! Core Definition
/// Destroys context-owned evaluation resources.
//! Parameters and Return Value
/// Pass the owned context after decode and callbacks are quiescent. Keep the model alive through
/// this call.
/// Returns void.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! Prompt and Tokenization

//! ================================================================
//! [5.02.10] llama_chat_apply_template
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// int32_t llama_chat_apply_template(const char* tmpl, const struct llama_chat_message* chat, size_t n_msg, bool add_ass, char* buf, int32_t length);
///
//! Core Definition
/// Renders role/content messages with a supported chat template. The template is separate from
/// tokenization.
//! Parameters and Return Value
/// Pass a supported template, message array and optional output buffer. Request the assistant
/// prefix when starting generation.
/// Returns the formatted size or a negative result for an unsupported or invalid template. Resize
/// when the returned size exceeds capacity.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.11] llama_tokenize
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// int32_t llama_tokenize(const struct llama_vocab* vocab, const char* text, int32_t text_len, llama_token* tokens, int32_t n_tokens_max, bool add_special, bool parse_special);
///
//! Core Definition
/// Converts prompt bytes to vocabulary token IDs under the model's tokenizer.
//! Parameters and Return Value
/// Pass byte length, output capacity and deliberate special-token policy. Check bounds before
/// converting size_t to int32_t.
/// Returns token count or a negative required capacity under the documented sizing contract. Handle
/// exceptional overflow sentinels separately.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.12] llama_token_to_piece
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// int32_t llama_token_to_piece(const struct llama_vocab* vocab, llama_token token, char* buf, int32_t length, int32_t lstrip, bool special);
///
//! Core Definition
/// Detokenizes one token into raw bytes. A token piece can contain part of a UTF-8 character.
//! Parameters and Return Value
/// Pass the vocabulary, token and writable capacity. Use byte framing rather than assuming C-string
/// termination.
/// Returns the byte count or negative required capacity. Assemble complete output before Unicode
/// decoding.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! Batch and Decode

//! ================================================================
//! [5.02.13] llama_batch_get_one
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// struct llama_batch llama_batch_get_one(llama_token* tokens, int32_t n_tokens);
///
//! Core Definition
/// Builds a borrowed single-sequence batch view over token IDs for the simple decode loop.
//! Parameters and Return Value
/// Pass live token storage and a valid count no larger than the configured batch. Keep it valid
/// through decode.
/// Returns a batch by value. It does not own the supplied token array.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.14] llama_decode
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// int32_t llama_decode(struct llama_context* ctx, struct llama_batch batch);
///
//! Core Definition
/// Evaluates a batch, advances sequence state and exposes logits for configured output tokens.
//! Parameters and Return Value
/// Pass a live context and a consistent batch. Respect context and KV capacity.
/// Zero indicates success. Nonzero decode status needs handling under the pinned version's recovery
/// contract.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.15] llama_vocab_is_eog
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// bool llama_vocab_is_eog(const struct llama_vocab* vocab, llama_token token);
///
//! Core Definition
/// Tests whether the vocabulary marks a token as end-of-generation. A model can have more than one
/// stop token.
//! Parameters and Return Value
/// Use the same vocabulary that produced the sampled token.
/// Returns bool. Stop before emitting an end-of-generation token.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! Sampler Chain Lifecycle

//! ================================================================
//! [5.02.16] llama_sampler_chain_default_params
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// struct llama_sampler_chain_params llama_sampler_chain_default_params(void);
///
//! Core Definition
/// Returns defaults for a sampler chain.
//! Parameters and Return Value
/// Use as the initial configuration for the pinned release.
/// Returns parameters by value.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.17] llama_sampler_chain_init
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// struct llama_sampler* llama_sampler_chain_init(struct llama_sampler_chain_params params);
///
//! Core Definition
/// Creates a chain to apply sampler stages in a specified order.
//! Parameters and Return Value
/// Pass initialized parameters. Add filtering stages before the final selection stage.
/// Returns an owning sampler-chain pointer.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.18] llama_sampler_chain_add
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// void llama_sampler_chain_add(struct llama_sampler* chain, struct llama_sampler* smpl);
///
//! Core Definition
/// Appends a stage and transfers its ownership to the chain.
//! Parameters and Return Value
/// Pass a valid chain and an unattached sampler. Add stages in the intended order.
/// Returns void. Free the chain to release its owned stages.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! Sampler Steps and Cleanup

//! ================================================================
//! [5.02.19] llama_sampler_init_top_k
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// struct llama_sampler* llama_sampler_init_top_k(int32_t k);
///
//! Core Definition
/// Constructs a stage that limits candidates to the highest-ranked tokens.
//! Parameters and Return Value
/// Choose a positive k for the shown filter. Ensure the configured chain retains at least one
/// candidate.
/// Returns a sampler. Transfer ownership to the chain or release it explicitly.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.20] llama_sampler_init_temp
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// struct llama_sampler* llama_sampler_init_temp(float t);
///
//! Core Definition
/// Constructs a stage that adjusts the logits with temperature before distribution sampling.
//! Parameters and Return Value
/// Pass a finite positive temperature for stochastic decoding. Validate user configuration before
/// using it.
/// Returns an owning sampler stage.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.21] llama_sampler_init_dist
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// struct llama_sampler* llama_sampler_init_dist(uint32_t seed);
///
//! Core Definition
/// Constructs the final stochastic selection stage with the supplied seed.
//! Parameters and Return Value
/// Place it after filtering and temperature stages. Use a fixed seed for local reproducibility
/// within a pinned setup.
/// Returns an owning stage. Equal seeds across backends do not establish identical floating-point
/// results.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! Sampling and Generation

//! ================================================================
//! [5.02.22] llama_sampler_sample
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// llama_token llama_sampler_sample(struct llama_sampler* smpl, struct llama_context* ctx, int32_t idx);
///
//! Core Definition
/// Samples from a selected logits row and accepts the token into sampler state according to the
/// helper contract.
//! Parameters and Return Value
/// Pass a live sampler and context after successful decode. Use -1 for the final available logits
/// in this loop.
/// Returns the selected token. Do not accept it a second time when using this helper.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.23] llama_sampler_free
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// void llama_sampler_free(struct llama_sampler* smpl);
///
//! Core Definition
/// Destroys a sampler or sampler chain with its owned stages.
//! Parameters and Return Value
/// Pass the owned sampler after generation stops. Do not separately free transferred stages.
/// Returns void.
//# Complete example  Guide/Examples/llama_native/main.cpp

//! ================================================================
//! [5.02.24] NativeGenerationLoop
/// Header / Library  <llama.h> · llama.cpp llama target
///
//! Signature / Prototype
/// struct NativeGenerationLoop;
///
//! Core Definition
/// Formats chat, tokenizes, decodes the prompt, then samples and decodes one token per step under
/// explicit limits.
//! Parameters and Return Value
/// Provide a pinned GGUF model, trusted prompt and bounded generation settings. Stop on EOG, budget
/// or cancellation.
/// Returns the assembled bytes or reports unsupported template, sizing or decode failure.
//# Complete example  Guide/Examples/llama_native/main.cpp
