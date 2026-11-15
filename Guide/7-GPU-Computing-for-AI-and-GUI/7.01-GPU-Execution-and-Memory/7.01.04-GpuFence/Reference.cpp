//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.01.04] GpuFence
//! ============================================================================
/// Index category: Common Device Interface
/// Header / Library: main.cpp · guide C++20 backend contracts

//! Signature / Prototype
/// struct GpuFence;

//! Definition and cost
/// Wraps a completion state. Waiting makes host consumption legal when the backend also supplies
/// the required memory visibility.

//! Parameters, return value and failure states
/// Use valid fences. Avoid blocking the UI thread for ordinary frame progress.
/// Ready reports whether work finished. Wait can surface work failure through the future.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_01_04
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.01-GPU-Execution-and-Memory/7.01.04-GpuFence/Example.cpp
