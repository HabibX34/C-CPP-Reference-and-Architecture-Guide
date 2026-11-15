//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.04.04] MTLBuffer
//! ============================================================================
/// Index category: Buffers and Kernels
/// Header / Library: <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks

//! Signature / Prototype
/// - (void*)contents;

//! Definition and cost
/// Represents a GPU-accessible allocation with a storage mode. Shared buffers can expose
/// CPU-accessible contents.

//! Parameters, return value and failure states
/// Use a compatible storage mode, correct byte offsets and synchronization. Private buffers need
/// staging for host access.
/// Returns the CPU pointer where applicable. Keep the buffer live while the pointer is used.

//! Platform and build
/// macOS · Xcode tools and compatible Metal/MPS device
/// From the repository root: cmake --build build --target guide_7_04_04
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.04-Metal-Compute-on-macOS/7.04.04-MTLBuffer/Example.mm
