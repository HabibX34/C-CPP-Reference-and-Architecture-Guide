//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! AI Inference and Native llama cpp Integration
//! ============================================================================
/// Architecture notes and reading order
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! HTTP and Native Inference
/// For loopback HTTP, serialize once and hold the payload until curl cleanup. JSON tree
/// construction, escaping, token framing and output assembly can allocate. The client keeps these
/// costs bounded and avoids constructing a new JSON object per network fragment. A write callback
/// receives arbitrary bytes. Preserve partial lines, assemble a full SSE event, parse its JSON,
/// validate its schema and deliver the delta only after the application has established the server
/// response contract. Read the final HTTP status, transport status and terminal marker separately.
///
/// Use explicit time, payload and response budgets. Bind a local server to loopback for a
/// local-only fixture. For a deployment with multiple local users, establish authentication and
/// local access policy. Use a bounded worker queue and cancel by request ID so stale chunks cannot
/// update a newer UI request. Distinguish queue delay, time to first token and decode throughput
/// when measuring responsiveness.
///
/// A native GGUF runner pins the model, tokenizer and template to a compatible llama.cpp release.
/// It owns model, context and sampler separately. Format the chat, tokenize using explicit lengths,
/// prefill, then sample and advance one position at a time. KV memory scales with context, model
/// structure, precision and the number of active sequences. Admission must account for the weights,
/// KV cache, compute scratch and GUI budget.
///

//! ONNX Tensors and Providers
/// Treat data, shape, dtype, strides, alignment, device placement and completion as a single
/// contract. CreateTensor with a user buffer borrows storage. A CPU pointer is readable after the
/// relevant work is complete. A GPU pointer requires a compatible provider, memory descriptor and
/// synchronization or a transfer to the host. I/O binding can reduce copies when the actual
/// placement matches the declared placement. Inspect graph partitioning to verify which provider
/// executes each operation.
///
/// libcurl callback size and error contract
/// https://curl.se/libcurl/c/CURLOPT_WRITEFUNCTION.html
/// nlohmann JSON parse contract
/// https://json.nlohmann.me/api/basic_json/parse/
/// llama.cpp release v0.9.0
/// https://github.com/ggml-org/llama.cpp/releases/tag/v0.9.0
/// llama.cpp C API declarations
/// https://github.com/ggml-org/llama.cpp/blob/v0.9.0/include/llama.h
/// llama.cpp HTTP server contract
/// https://github.com/ggml-org/llama.cpp/tree/v0.9.0/tools/server
/// ONNX Runtime C integration
/// https://onnxruntime.ai/docs/get-started/with-c.html
/// ONNX Runtime execution providers
/// https://onnxruntime.ai/docs/execution-providers/
