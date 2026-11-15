//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.01] GPU Execution and Memory
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Common Device Interface

//! ================================================================
//! [7.01.01] GpuDevice
/// Header / Library  main.cpp · guide C++20 backend contracts
///
//! Signature / Prototype
/// class GpuDevice;
///
//! Core Definition
/// Owns a command submission domain and produces buffers and completion fences. The example uses a
/// CPU executor to test ownership without graphics hardware.
//! Parameters and Return Value
/// Select a backend and limits at startup. Submit commands only for resources owned by that
/// backend.
/// Allocates or submits work, or reports invalid budgets or queue state.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.01.02] GpuBuffer
/// Header / Library  main.cpp · guide C++20 backend contracts
///
//! Signature / Prototype
/// struct GpuBuffer;
///
//! Core Definition
/// Represents owned storage. The fixture uses shared ownership so recorded work pins the buffer
/// until completion.
//! Parameters and Return Value
/// Create through the device and keep layout, size and access requirements explicit. Avoid resizing
/// in flight.
/// Provides an owned backing allocation or a validation/allocation error.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.01.03] CommandEncoder
/// Header / Library  main.cpp · guide C++20 backend contracts
///
//! Signature / Prototype
/// struct CommandEncoder;
///
//! Core Definition
/// Records operations and their captured resources before submission. Native implementations record
/// backend commands instead of CPU callables.
//! Parameters and Return Value
/// Record operations in dependency order and transfer the encoder at submission.
/// Produces a batch with stable resource references. A moved batch cannot be submitted twice.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.01.04] GpuFence
/// Header / Library  main.cpp · guide C++20 backend contracts
///
//! Signature / Prototype
/// struct GpuFence;
///
//! Core Definition
/// Wraps a completion state. Waiting makes host consumption legal when the backend also supplies
/// the required memory visibility.
//! Parameters and Return Value
/// Use valid fences. Avoid blocking the UI thread for ordinary frame progress.
/// Ready reports whether work finished. Wait can surface work failure through the future.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! CPU Reference and Benchmark

//! ================================================================
//! [7.01.05] matmul_reference
/// Header / Library  main.cpp · guide C++20 backend contracts
///
//! Signature / Prototype
/// std::vector<float> matmul_reference(GemmShape shape, std::span<const float> a, std::span<const float> b);
///
//! Core Definition
/// Computes a row-major matrix product with double accumulation for comparison.
//! Parameters and Return Value
/// Pass exact M×K and K×N element counts. Validate dimensions before multiplication.
/// Returns M×N reference values or throws for an invalid size.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.01.06] compare_tensors
/// Header / Library  main.cpp · guide C++20 backend contracts
///
//! Signature / Prototype
/// bool compare_tensors(std::span<const float> a, std::span<const float> b, float absolute, float relative);
///
//! Core Definition
/// Checks each pair against absolute plus relative error tolerance and rejects nonfinite values.
//! Parameters and Return Value
/// Use the tolerance appropriate to dtype, accumulation mode and input scale.
/// Returns false on shape mismatch, invalid tolerance or any differing element beyond the bound.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.01.07] GemmBenchmark
/// Header / Library  main.cpp · guide C++20 backend contracts
///
//! Signature / Prototype
/// struct GemmBenchmark;
///
//! Core Definition
/// Separates correctness from timing and records a warmup and measured CPU pass in the fixture.
//! Parameters and Return Value
/// Use matching data, sizes and precision. For GPU timing use native events and report transfer
/// separately.
/// Returns duration for a measured operation. Do not infer hardware throughput from the CPU
/// fixture.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! Buffer Layout and Scheduling

//! ================================================================
//! [7.01.08] GemmShape
/// Header / Library  main.cpp · guide C++20 backend contracts
///
//! Signature / Prototype
/// struct GemmShape;
///
//! Core Definition
/// Defines M output rows, N output columns and K shared terms. It checks products against
/// allocation limits.
//! Parameters and Return Value
/// Pass positive extents. State row-major layout and element sizes explicitly.
/// Returns checked element counts or throws.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.01.09] UploadRing
/// Header / Library  main.cpp · guide C++20 backend contracts
///
//! Signature / Prototype
/// class UploadRing;
///
//! Core Definition
/// Tracks staging slots whose reuse is gated by prior completion. The ring avoids rewriting memory
/// while a consumer still reads it.
//! Parameters and Return Value
/// Acquire a retired slot and associate its completion fence after submission. Use backpressure
/// when all slots are busy.
/// Returns an available index or no slot. No reuse occurs before completion.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.01.10] FramesInFlight
/// Header / Library  main.cpp · guide C++20 backend contracts
///
//! Signature / Prototype
/// class FramesInFlight;
///
//! Core Definition
/// Bounds submitted but unretired frames. Latency and allocation pressure increase with more queued
/// work.
//! Parameters and Return Value
/// Choose a positive limit and retire completed fences. Keep presentation lifetime separate where
/// necessary.
/// Returns admission success or backpressure.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.01.11] DeviceBudget
/// Header / Library  main.cpp · guide C++20 backend contracts
///
//! Signature / Prototype
/// struct DeviceBudget;
///
//! Core Definition
/// Checks requested byte counts against an application budget. Real deployments also query the
/// device and driver budget.
//! Parameters and Return Value
/// Account for staging, weights, activations, KV cache and swapchain resources. Validate products
/// before reserving.
/// Returns whether a byte reservation fits.
//# Complete example  Guide/Examples/gpu_core/main.cpp
