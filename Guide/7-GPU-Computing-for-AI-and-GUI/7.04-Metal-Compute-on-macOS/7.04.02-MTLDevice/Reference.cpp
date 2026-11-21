//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.04.02] MTLDevice
//! ============================================================================
/// Index category: Device and Queues
/// Header / Library: <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks

//! Signature / Prototype
/// - (nullable id<MTLCommandQueue>)newCommandQueue;

//! Definition and cost
/// The Metal device protocol creates device resources, libraries, pipelines and command queues.

//! Parameters, return value and failure states
/// Select a live device and compatible storage mode. Keep resources from the same device
/// together.
/// Creation methods return objects or nil and often provide NSError diagnostics.

//! Platform and build
/// macOS · Xcode tools and compatible Metal/MPS device
/// From the repository root: cmake --build build --target guide_7_04_02
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.04-Metal-Compute-on-macOS/7.04.02-MTLDevice/Example.mm
