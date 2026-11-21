//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.04.01] MTLCreateSystemDefaultDevice
//! ============================================================================
/// Index category: Device and Queues
/// Header / Library: <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks

//! Signature / Prototype
/// id<MTLDevice> MTLCreateSystemDefaultDevice(void);

//! Definition and cost
/// Obtains the default Metal device, when available on the host.

//! Parameters, return value and failure states
/// Call from an Objective-C++ or Objective-C target linking Metal. Query feature requirements on
/// the result.
/// Returns an object or nil when no supported device is available.

//! Platform and build
/// macOS · Xcode tools and compatible Metal/MPS device
/// From the repository root: cmake --build build --target guide_7_04_01
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.04-Metal-Compute-on-macOS/7.04.01-MTLCreateSystemDefaultDevice/Example.mm
