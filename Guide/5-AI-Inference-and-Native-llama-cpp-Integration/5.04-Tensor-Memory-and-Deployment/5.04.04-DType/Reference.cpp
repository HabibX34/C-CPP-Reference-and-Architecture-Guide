//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.04.04] DType
//! ============================================================================
/// Index category: Shape, Strides and Ownership
/// Header / Library: main.cpp · guide C++20 tensor and deployment contracts

//! Signature / Prototype
/// enum class DType { f32, u8 };

//! Definition and cost
/// Separates element interpretation from buffer byte size. An adapter maps it to the runtime's
/// exact element type.

//! Parameters, return value and failure states
/// Provide a supported dtype and validated byte width.
/// The selected enum yields a known width or a validation failure.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_5_04_04
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.04-Tensor-Memory-and-Deployment/5.04.04-DType/Example.cpp
