//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.01.11] DeviceBudget
//! ============================================================================
/// Index category: Buffer Layout and Scheduling
/// Header / Library: main.cpp · guide C++20 backend contracts

//! Signature / Prototype
/// struct DeviceBudget;

//! Definition and cost
/// Checks requested byte counts against an application budget. Real deployments also query the
/// device and driver budget.

//! Parameters, return value and failure states
/// Account for staging, weights, activations, KV cache and swapchain resources. Validate products
/// before reserving.
/// Returns whether a byte reservation fits.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_01_11
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.01-GPU-Execution-and-Memory/7.01.11-DeviceBudget/Example.cpp
