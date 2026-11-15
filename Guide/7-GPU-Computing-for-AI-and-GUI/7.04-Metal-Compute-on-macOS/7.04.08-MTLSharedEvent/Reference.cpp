//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.04.08] MTLSharedEvent
//! ============================================================================
/// Index category: Dispatch and Completion
/// Header / Library: <Metal/Metal.h>, <MetalPerformanceShaders/MetalPerformanceShaders.h> · Apple
/// frameworks

//! Signature / Prototype
/// @property (atomic) uint64_t signaledValue;

//! Definition and cost
/// Represents an ordered event value for GPU/CPU or cross-queue coordination where supported.

//! Parameters, return value and failure states
/// Encode a signal using a monotonically increasing value. Respect event ownership and avoid
/// cycles.
/// CPU observation of signaledValue follows the API contract. Completion state remains separately
/// useful for errors.

//! Platform and build
/// macOS · Xcode tools and compatible Metal/MPS device
/// From the repository root: cmake --build build --target guide_7_04_08
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.04-Metal-Compute-on-macOS/7.04.08-MTLSharedEvent/Example.mm
