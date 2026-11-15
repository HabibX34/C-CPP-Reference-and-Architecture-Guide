//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.04] Metal Compute on macOS
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Device and Queues

//! ================================================================
//! [7.04.01] MTLCreateSystemDefaultDevice
/// Header / Library  <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks
///
//! Signature / Prototype
/// id<MTLDevice> MTLCreateSystemDefaultDevice(void);
///
//! Core Definition
/// Obtains the default Metal device, when available on the host.
//! Parameters and Return Value
/// Call from an Objective-C++ or Objective-C target linking Metal. Query feature requirements on
/// the result.
/// Returns an object or nil when no supported device is available.
//# Complete example  Guide/Examples/metal_gemm/main.mm

//! ================================================================
//! [7.04.02] MTLDevice
/// Header / Library  <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks
///
//! Signature / Prototype
/// - (nullable id<MTLCommandQueue>)newCommandQueue;
///
//! Core Definition
/// The Metal device protocol creates device resources, libraries, pipelines and command queues.
//! Parameters and Return Value
/// Select a live device and compatible storage mode. Keep resources from the same device together.
/// Creation methods return objects or nil and often provide NSError diagnostics.
//# Complete example  Guide/Examples/metal_gemm/main.mm

//! ================================================================
//! [7.04.03] MTLCommandQueue
/// Header / Library  <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks
///
//! Signature / Prototype
/// - (nullable id<MTLCommandBuffer>)commandBuffer;
///
//! Core Definition
/// Produces command buffers for work submitted through that queue.
//! Parameters and Return Value
/// Hold the queue and resources through encoding. Use an autorelease pool on worker threads that
/// create Objective-C objects.
/// Returns a command buffer or nil.
//# Complete example  Guide/Examples/metal_gemm/main.mm

//! Buffers and Kernels

//! ================================================================
//! [7.04.04] MTLBuffer
/// Header / Library  <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks
///
//! Signature / Prototype
/// - (void*)contents;
///
//! Core Definition
/// Represents a GPU-accessible allocation with a storage mode. Shared buffers can expose
/// CPU-accessible contents.
//! Parameters and Return Value
/// Use a compatible storage mode, correct byte offsets and synchronization. Private buffers need
/// staging for host access.
/// Returns the CPU pointer where applicable. Keep the buffer live while the pointer is used.
//# Complete example  Guide/Examples/metal_gemm/main.mm

//! ================================================================
//! [7.04.05] MTLComputePipelineState
/// Header / Library  <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks
///
//! Signature / Prototype
/// - (NSUInteger)threadExecutionWidth;
///
//! Core Definition
/// Stores compiled compute state and exposes execution geometry limits.
//! Parameters and Return Value
/// Create from a valid MTLFunction and select threadgroups within pipeline constraints.
/// Reports SIMD width and related limits through its properties. Pipeline creation can return nil
/// and NSError.
//# Complete example  Guide/Examples/metal_gemm/main.mm

//! ================================================================
//! [7.04.06] MTLComputeCommandEncoder
/// Header / Library  <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks
///
//! Signature / Prototype
/// - (void)dispatchThreads:(MTLSize)threadsPerGrid threadsPerThreadgroup:(MTLSize)threadsPerThreadgroup;
///
//! Core Definition
/// Encodes resources, compute state and dispatch geometry into a command buffer.
//! Parameters and Return Value
/// Bind resources at the indices declared by the MSL kernel. End encoding before another encoder or
/// submission.
/// Returns void. Command-buffer completion provides execution status.
//# Complete example  Guide/Examples/metal_gemm/main.mm

//! Dispatch and Completion

//! ================================================================
//! [7.04.07] MTLCommandBuffer
/// Header / Library  <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks
///
//! Signature / Prototype
/// - (void)commit;
/// - (void)waitUntilCompleted;
///
//! Core Definition
/// Records encoder work and submits it when committed. Completion status includes runtime failure.
//! Parameters and Return Value
/// End all encoders before commit. Wait off the UI thread when a blocking readback is needed.
/// Commit and wait return void. Inspect status and error after completion.
//# Complete example  Guide/Examples/metal_gemm/main.mm

//! ================================================================
//! [7.04.08] MTLSharedEvent
/// Header / Library  <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks
///
//! Signature / Prototype
/// @property (atomic) uint64_t signaledValue;
///
//! Core Definition
/// Represents an ordered event value for GPU/CPU or cross-queue coordination where supported.
//! Parameters and Return Value
/// Encode a signal using a monotonically increasing value. Respect event ownership and avoid
/// cycles.
/// CPU observation of signaledValue follows the API contract. Completion state remains separately
/// useful for errors.
//# Complete example  Guide/Examples/metal_gemm/main.mm

//! ================================================================
//! [7.04.09] MPSMatrixMultiplication
/// Header / Library  <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks
///
//! Signature / Prototype
/// - (void)encodeToCommandBuffer:(id<MTLCommandBuffer>)commandBuffer leftMatrix:(MPSMatrix*)leftMatrix rightMatrix:(MPSMatrix*)rightMatrix resultMatrix:(MPSMatrix*)resultMatrix;
///
//! Core Definition
/// Encodes a tuned Metal Performance Shaders matrix product into an existing command buffer.
//! Parameters and Return Value
/// Supply compatible descriptors, data type, row stride and dimensions with the expected transpose
/// configuration.
/// Returns void. Check the command buffer and numerical output after completion.
//# Complete example  Guide/Examples/metal_gemm/main.mm
