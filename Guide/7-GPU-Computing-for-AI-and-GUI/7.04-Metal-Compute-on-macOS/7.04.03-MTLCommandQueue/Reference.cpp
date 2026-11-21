//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.04.03] MTLCommandQueue
//! ============================================================================
/// Index category: Device and Queues
/// Header / Library: <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks

//! Signature / Prototype
/// - (nullable id<MTLCommandBuffer>)commandBuffer;

//! Definition and cost
/// Produces command buffers for work submitted through that queue.

//! Parameters, return value and failure states
/// Hold the queue and resources through encoding. Use an autorelease pool on worker threads that
/// create Objective-C objects.
/// Returns a command buffer or nil.

//! Platform and build
/// macOS · Xcode tools and compatible Metal/MPS device
/// From the repository root: cmake --build build --target guide_7_04_03
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.04-Metal-Compute-on-macOS/7.04.03-MTLCommandQueue/Example.mm
