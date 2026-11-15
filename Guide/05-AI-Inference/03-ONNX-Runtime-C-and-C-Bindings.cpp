//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03] ONNX Runtime C and C++ Bindings
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Versioned API Table

//! ================================================================
//! [5.03.01] OrtGetApiBase
/// Header / Library  <onnxruntime_c_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// const OrtApiBase* ORT_API_CALL OrtGetApiBase(void) NO_EXCEPTION;
///
//! Core Definition
/// Obtains the stable base entry point for versioned ONNX Runtime API tables.
//! Parameters and Return Value
/// Link or load a matching runtime. Request the header's API version from the returned base.
/// Returns a borrowed base pointer.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! ================================================================
//! [5.03.02] OrtApiBase::GetApi
/// Header / Library  <onnxruntime_c_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// const OrtApi* (ORT_API_CALL* GetApi)(uint32_t version) NO_EXCEPTION;
///
//! Core Definition
/// Negotiates access to a particular C API table layout.
//! Parameters and Return Value
/// Pass ORT_API_VERSION from the header used at compile time.
/// Returns a borrowed table or null for an unsupported version.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! ================================================================
//! [5.03.03] OrtApi::GetErrorMessage
/// Header / Library  <onnxruntime_c_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// const char* (ORT_API_CALL* GetErrorMessage)(const OrtStatus* status) NO_EXCEPTION;
///
//! Core Definition
/// Returns the diagnostic string stored inside an OrtStatus.
//! Parameters and Return Value
/// Pass a non-null status. Copy any text needed after status release.
/// Returns borrowed text.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! ================================================================
//! [5.03.04] OrtApi::ReleaseStatus
/// Header / Library  <onnxruntime_c_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// void (ORT_API_CALL* ReleaseStatus)(OrtStatus* input) NO_EXCEPTION;
///
//! Core Definition
/// Releases a status object returned by a failed API call.
//! Parameters and Return Value
/// Pass the owned failure status after reading diagnostic fields.
/// Returns void. A null status represents success in APIs that return OrtStatus*.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! Session Setup

//! ================================================================
//! [5.03.05] Ort::Env
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// Env(OrtLoggingLevel logging_level = ORT_LOGGING_LEVEL_WARNING, const char* logid = "");
///
//! Core Definition
/// Provides runtime environment and logging state shared by sessions.
//! Parameters and Return Value
/// Choose log severity and identifier. Keep the environment alive for its sessions.
/// Constructs an owning wrapper or throws Ort::Exception.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! ================================================================
//! [5.03.06] Ort::SessionOptions
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// SessionOptions();
///
//! Core Definition
/// Holds graph, threading and execution-provider configuration for session construction.
//! Parameters and Return Value
/// Create options and append available providers in deliberate priority order. Configure fallback
/// policy.
/// Constructs a wrapper. Provider registration and setting calls can throw.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! ================================================================
//! [5.03.07] Ort::Session
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// Session(const Env& env, const ORTCHAR_T* model_path, const SessionOptions& options);
///
//! Core Definition
/// Loads a model and builds an executable graph/session using the configured providers.
//! Parameters and Return Value
/// Use a platform-native path and environment with sufficient lifetime. Validate model metadata and
/// expected I/O.
/// Constructs a session or throws. Destroy it before its environment.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! ================================================================
//! [5.03.08] Ort::Session::Run
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// std::vector<Value> Run(const RunOptions& options, const char* const* input_names, const Value* input_values, size_t input_count, const char* const* output_names, size_t output_count);
///
//! Core Definition
/// Executes the graph with named inputs and fetches named results. Runtime allocations and provider
/// transfers can occur.
//! Parameters and Return Value
/// Pass matched arrays and counts. Hold referenced tensor buffers through execution.
/// Returns owned result wrappers or throws. Validate shapes, dtype and placement before reading
/// output.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! Tensor Wrapping and Output

//! ================================================================
//! [5.03.09] Ort::MemoryInfo::CreateCpu
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// static MemoryInfo CreateCpu(OrtAllocatorType type, OrtMemType mem_type);
///
//! Core Definition
/// Constructs memory-placement metadata for CPU tensors. It does not allocate the tensor's storage.
//! Parameters and Return Value
/// Choose the allocator and memory type expected by the target API.
/// Returns an owning MemoryInfo wrapper or throws.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! ================================================================
//! [5.03.10] Ort::Value::CreateTensor
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// template<typename T> static Value CreateTensor(const OrtMemoryInfo* info, T* p_data, size_t p_data_element_count, const int64_t* shape, size_t shape_len);
///
//! Core Definition
/// Wraps an existing typed buffer as a tensor using declared shape and memory placement.
//! Parameters and Return Value
/// Pass the correct element count, live aligned buffer and shape. Non-CPU storage needs its
/// provider's memory metadata.
/// Returns a value wrapper that borrows the caller's data in this overload. Wrong lengths or shapes
/// can fail.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! ================================================================
//! [5.03.11] Ort::Value::GetTensorData
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// template<typename R> const R* GetTensorData() const;
///
//! Core Definition
/// Borrows the backing pointer of a tensor value. The typed helper does not perform a general dtype
/// conversion.
//! Parameters and Return Value
/// Confirm tensor kind, dtype, element count and CPU accessibility first. Keep the value alive.
/// Returns a borrowed pointer. A device pointer cannot be read as host memory.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! Device Binding

//! ================================================================
//! [5.03.12] Ort::IoBinding
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// explicit IoBinding(Session& session);
///
//! Core Definition
/// Associates prebound inputs and output placement with a session. It can avoid avoidable
/// host/device copies.
//! Parameters and Return Value
/// Pass a session and retain all bound buffers for the binding and run.
/// Constructs a binding or throws. Clear/rebind when shapes or ownership change.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! ================================================================
//! [5.03.13] Ort::IoBinding::BindInput
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// void BindInput(const char* name, const Value& value);
///
//! Core Definition
/// Binds a named input tensor to the execution. Runtime copies can still occur if provider
/// placement differs.
//! Parameters and Return Value
/// Pass an input name and compatible tensor value. Synchronize producer work if using a device
/// buffer.
/// Returns void or throws. Keep input storage valid until the run finishes.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! ================================================================
//! [5.03.14] Ort::IoBinding::BindOutput
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// void BindOutput(const char* name, const OrtMemoryInfo*);
///
//! Core Definition
/// Requests output allocation in the given memory placement. Another overload binds a concrete
/// output Value.
//! Parameters and Return Value
/// Pass the output name and a compatible placement descriptor. For dynamic output use allocation by
/// the runtime.
/// Returns void or throws. Fetch the owned result values after execution.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! Runtime Providers

//! ================================================================
//! [5.03.15] CPU EP
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// // Default provider in a CPU-enabled ONNX Runtime package.
///
//! Core Definition
/// Executes supported kernels on the host. It commonly serves as fallback for nodes that an
/// accelerated provider does not take.
//! Parameters and Return Value
/// Use the default session options for the fixture. Configure thread pools and fallback
/// intentionally in deployments.
/// Availability comes from the build. Check output placement and profiling before claiming
/// acceleration.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! ================================================================
//! [5.03.16] CUDA EP
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// SessionOptions& AppendExecutionProvider_CUDA(const OrtCUDAProviderOptions& provider_options);
///
//! Core Definition
/// Adds NVIDIA CUDA execution for supported graph partitions. Host and GPU package versions must
/// match.
//! Parameters and Return Value
/// Use a CUDA-enabled ONNX Runtime package and compatible CUDA/cuDNN. Set device and memory options
/// for the target.
/// Returns the options reference or throws on unavailable provider/dependency errors.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! ================================================================
//! [5.03.17] DirectML EP
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// OrtStatus* ORT_API_CALL OrtSessionOptionsAppendExecutionProvider_DML(OrtSessionOptions* options, int device_id) NO_EXCEPTION;
///
//! Core Definition
/// Adds DirectML execution on a compatible Windows adapter. Provider settings have restrictions on
/// session execution and memory patterns.
//! Parameters and Return Value
/// Use a DirectML-enabled package. Disable memory patterns and use sequential execution as
/// documented.
/// Returns null status on success or a status to release.
//# Complete example  Guide/Examples/onnx_inference/main.cpp

//! ================================================================
//! [5.03.18] CoreML EP
/// Header / Library  <onnxruntime_cxx_api.h> · onnxruntime shared library
///
//! Signature / Prototype
/// OrtStatus* ORT_API_CALL OrtSessionOptionsAppendExecutionProvider_CoreML(OrtSessionOptions* options, uint32_t coreml_flags) NO_EXCEPTION;
///
//! Core Definition
/// Adds Core ML execution for compatible Apple platforms and graph partitions. Actual hardware use
/// depends on the provider and compute-unit policy.
//! Parameters and Return Value
/// Use a CoreML-enabled package and appropriate flags. Test models with the intended deployment
/// target.
/// Returns null on success or a status describing the registration failure.
//# Complete example  Guide/Examples/onnx_inference/main.cpp
