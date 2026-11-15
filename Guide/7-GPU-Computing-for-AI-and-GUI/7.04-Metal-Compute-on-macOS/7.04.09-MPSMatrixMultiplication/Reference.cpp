//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.04.09] MPSMatrixMultiplication
//! ============================================================================
/// Index category: Dispatch and Completion
/// Header / Library: <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks

//! Signature / Prototype
/// - (void)encodeToCommandBuffer:(id<MTLCommandBuffer>)commandBuffer leftMatrix:(MPSMatrix*)leftMatrix rightMatrix:(MPSMatrix*)rightMatrix resultMatrix:(MPSMatrix*)resultMatrix;

//! Definition and cost
/// Encodes a tuned Metal Performance Shaders matrix product into an existing command buffer.

//! Parameters, return value and failure states
/// Supply compatible descriptors, data type, row stride and dimensions with the expected
/// transpose configuration.
/// Returns void. Check the command buffer and numerical output after completion.

//! Platform and build
/// macOS · Xcode tools and compatible Metal/MPS device
/// From the repository root: cmake --build build --target guide_7_04_09
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.04-Metal-Compute-on-macOS/7.04.09-MPSMatrixMultiplication/Example.mm
