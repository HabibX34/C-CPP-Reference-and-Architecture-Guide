//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.01.02] GpuBuffer
//! ============================================================================
/// Index category: Common Device Interface
/// Header / Library: main.cpp · guide C++20 backend contracts

//! Signature / Prototype
/// struct GpuBuffer;

//! Definition and cost
/// Represents owned storage. The fixture uses shared ownership so recorded work pins the buffer
/// until completion.

//! Parameters, return value and failure states
/// Create through the device and keep layout, size and access requirements explicit. Avoid
/// resizing in flight.
/// Provides an owned backing allocation or a validation/allocation error.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_01_02
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.01-GPU-Execution-and-Memory/7.01.02-GpuBuffer/Example.cpp
