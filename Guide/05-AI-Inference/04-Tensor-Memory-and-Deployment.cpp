//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.04] Tensor Memory and Deployment
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Shape, Strides and Ownership

//! ================================================================
//! [5.04.01] TensorShape
/// Header / Library  main.cpp · guide C++20 tensor and deployment contracts
///
//! Signature / Prototype
/// struct TensorShape;
///
//! Core Definition
/// Stores extents and computes an overflow-checked element count. Runtime dimensions are validated
/// before allocation.
//! Parameters and Return Value
/// Pass positive bounded dimensions for this example. Resolve dynamic model dimensions from the
/// request first.
/// Returns the number of elements or raises an error on overflow or invalid shape.
//# Complete example  Guide/Examples/tensor_infer/main.cpp

//! ================================================================
//! [5.04.02] TensorView
/// Header / Library  main.cpp · guide C++20 tensor and deployment contracts
///
//! Signature / Prototype
/// struct TensorView;
///
//! Core Definition
/// Borrows byte storage together with shape and dtype. The owning buffer and its backing allocation
/// must outlive use.
//! Parameters and Return Value
/// Supply compatible contiguous bytes and metadata. Noncontiguous layouts need explicit stride
/// support or a copy.
/// Provides a checked view without transferring ownership.
//# Complete example  Guide/Examples/tensor_infer/main.cpp

//! ================================================================
//! [5.04.03] TensorBuffer
/// Header / Library  main.cpp · guide C++20 tensor and deployment contracts
///
//! Signature / Prototype
/// struct TensorBuffer;
///
//! Core Definition
/// Owns a CPU tensor backing store and shape metadata. It can return views and keeps typed
/// alignment through a vector of floats.
//! Parameters and Return Value
/// Allocate after validating the count and byte budget. Do not resize while outstanding borrowers
/// exist.
/// Returns an owning buffer or raises allocation/validation errors.
//# Complete example  Guide/Examples/tensor_infer/main.cpp

//! ================================================================
//! [5.04.04] DType
/// Header / Library  main.cpp · guide C++20 tensor and deployment contracts
///
//! Signature / Prototype
/// enum class DType { f32, u8 };
///
//! Core Definition
/// Separates element interpretation from buffer byte size. An adapter maps it to the runtime's
/// exact element type.
//! Parameters and Return Value
/// Provide a supported dtype and validated byte width.
/// The selected enum yields a known width or a validation failure.
//# Complete example  Guide/Examples/tensor_infer/main.cpp

//! Validation and Transfer

//! ================================================================
//! [5.04.05] TensorValidator
/// Header / Library  main.cpp · guide C++20 tensor and deployment contracts
///
//! Signature / Prototype
/// struct TensorValidator;
///
//! Core Definition
/// Compares expected element count, type width and exact contiguous byte length.
//! Parameters and Return Value
/// Pass a view and an application size cap. Validate before native API calls.
/// Returns success or throws when shape and storage disagree.
//# Complete example  Guide/Examples/tensor_infer/main.cpp

//! ================================================================
//! [5.04.06] DeviceTensorLease
/// Header / Library  main.cpp · guide C++20 tensor and deployment contracts
///
//! Signature / Prototype
/// class DeviceTensorLease;
///
//! Core Definition
/// Keeps a backing owner pinned through an asynchronous completion future. The example uses a CPU
/// future as a completion adapter.
//! Parameters and Return Value
/// Move a non-null resource owner and a valid fence-like future into the lease. Release on a worker
/// that can wait.
/// The lease blocks at release if completion has not arrived. Provider-specific error handling
/// remains separate.
//# Complete example  Guide/Examples/tensor_infer/main.cpp

//! ================================================================
//! [5.04.07] InferenceContractTests
/// Header / Library  main.cpp · guide C++20 tensor and deployment contracts
///
//! Signature / Prototype
/// struct InferenceContractTests;
///
//! Core Definition
/// Exercises shape overflow, byte mismatch, owner lifetime and queue backpressure.
//! Parameters and Return Value
/// Use synthetic data before attaching a real model or device.
/// Returns pass/fail. Model-level parity needs a separate fixture.
//# Complete example  Guide/Examples/tensor_infer/main.cpp

//! Model Packaging and Operations

//! ================================================================
//! [5.04.08] GGUF Model Manifest
/// Header / Library  main.cpp · guide C++20 tensor and deployment contracts
///
//! Signature / Prototype
/// struct GgufModelManifest;
///
//! Core Definition
/// Records the model hash, tokenizer/chat expectations and context budget needed by llama.cpp
/// deployment.
//! Parameters and Return Value
/// Supply a pinned artifact digest and validated format metadata. Verify the digest against the
/// actual bytes.
/// Reject invalid limits or digest format. A well-formed manifest alone does not establish
/// provenance.
//# Complete example  Guide/Examples/tensor_infer/main.cpp

//! ================================================================
//! [5.04.09] ONNX Model Manifest
/// Header / Library  main.cpp · guide C++20 tensor and deployment contracts
///
//! Signature / Prototype
/// struct OnnxModelManifest;
///
//! Core Definition
/// Records the model digest, input name/shape and dtype contract for the deployment.
//! Parameters and Return Value
/// Record model opset/provider requirements separately from actual runtime support. Validate names
/// and dimensions before binding.
/// Returns a usable contract or rejects inconsistent metadata.
//# Complete example  Guide/Examples/tensor_infer/main.cpp

//! ================================================================
//! [5.04.10] InferenceBackpressure
/// Header / Library  main.cpp · guide C++20 tensor and deployment contracts
///
//! Signature / Prototype
/// class InferenceBackpressure;
///
//! Core Definition
/// Bounds admitted work using a fixed-capacity queue. The example implements a single-threaded core
/// that a worker adapter can protect.
//! Parameters and Return Value
/// Set capacity and pass bounded requests. Choose reject, wait or replace behavior explicitly at
/// ingress.
/// Enqueue returns false when full. Pop reports an empty queue without blocking.
//# Complete example  Guide/Examples/tensor_infer/main.cpp
