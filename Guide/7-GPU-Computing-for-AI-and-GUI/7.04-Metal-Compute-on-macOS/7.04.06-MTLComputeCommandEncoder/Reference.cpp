//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.04.06] MTLComputeCommandEncoder
//! ============================================================================
/// Index category: Buffers and Kernels
/// Header / Library: <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks

//! Signature / Prototype
/// - (void)dispatchThreads:(MTLSize)threadsPerGrid threadsPerThreadgroup:(MTLSize)threadsPerThreadgroup;

//! Definition and cost
/// Encodes resources, compute state and dispatch geometry into a command buffer.

//! Parameters, return value and failure states
/// Bind resources at the indices declared by the MSL kernel. End encoding before another encoder
/// or submission.
/// Returns void. Command-buffer completion provides execution status.

//! Platform and build
/// macOS · Xcode tools and compatible Metal/MPS device
/// From the repository root: cmake --build build --target guide_7_04_06
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.04-Metal-Compute-on-macOS/7.04.06-MTLComputeCommandEncoder/Example.mm
