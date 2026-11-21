//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.04.07] MTLCommandBuffer
//! ============================================================================
/// Index category: Dispatch and Completion
/// Header / Library: <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks

//! Signature / Prototype
/// - (void)commit;
/// - (void)waitUntilCompleted;

//! Definition and cost
/// Records encoder work and submits it when committed. Completion status includes runtime
/// failure.

//! Parameters, return value and failure states
/// End all encoders before commit. Wait off the UI thread when a blocking readback is needed.
/// Commit and wait return void. Inspect status and error after completion.

//! Platform and build
/// macOS · Xcode tools and compatible Metal/MPS device
/// From the repository root: cmake --build build --target guide_7_04_07
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.04-Metal-Compute-on-macOS/7.04.07-MTLCommandBuffer/Example.mm
