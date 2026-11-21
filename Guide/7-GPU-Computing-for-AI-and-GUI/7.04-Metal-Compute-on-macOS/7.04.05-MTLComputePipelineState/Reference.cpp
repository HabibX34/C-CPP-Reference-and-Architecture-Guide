//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.04.05] MTLComputePipelineState
//! ============================================================================
/// Index category: Buffers and Kernels
/// Header / Library: <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks

//! Signature / Prototype
/// - (NSUInteger)threadExecutionWidth;

//! Definition and cost
/// Stores compiled compute state and exposes execution geometry limits.

//! Parameters, return value and failure states
/// Create from a valid MTLFunction and select threadgroups within pipeline constraints.
/// Reports SIMD width and related limits through its properties. Pipeline creation can return nil
/// and NSError.

//! Platform and build
/// macOS · Xcode tools and compatible Metal/MPS device
/// From the repository root: cmake --build build --target guide_7_04_05
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.04-Metal-Compute-on-macOS/7.04.05-MTLComputePipelineState/Example.mm
