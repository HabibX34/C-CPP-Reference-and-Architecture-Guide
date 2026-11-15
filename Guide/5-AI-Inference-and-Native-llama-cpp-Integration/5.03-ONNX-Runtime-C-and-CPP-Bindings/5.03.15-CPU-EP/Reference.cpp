//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.15] CPU EP
//! ============================================================================
/// Index category: Runtime Providers
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// // Default provider in a CPU-enabled ONNX Runtime package.

//! Definition and cost
/// Executes supported kernels on the host. It commonly serves as fallback for nodes that an
/// accelerated provider does not take.

//! Parameters, return value and failure states
/// Use the default session options for the fixture. Configure thread pools and fallback
/// intentionally in deployments.
/// Availability comes from the build. Check output placement and profiling before claiming
/// acceleration.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_15
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.15-CPU-EP/Example.cpp
