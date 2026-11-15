//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.01.01] GpuDevice
//! ============================================================================
/// Index category: Common Device Interface
/// Header / Library: main.cpp · guide C++20 backend contracts

//! Signature / Prototype
/// class GpuDevice;

//! Definition and cost
/// Owns a command submission domain and produces buffers and completion fences. The example uses
/// a CPU executor to test ownership without graphics hardware.

//! Parameters, return value and failure states
/// Select a backend and limits at startup. Submit commands only for resources owned by that
/// backend.
/// Allocates or submits work, or reports invalid budgets or queue state.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_01_01
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.01-GPU-Execution-and-Memory/7.01.01-GpuDevice/Example.cpp
