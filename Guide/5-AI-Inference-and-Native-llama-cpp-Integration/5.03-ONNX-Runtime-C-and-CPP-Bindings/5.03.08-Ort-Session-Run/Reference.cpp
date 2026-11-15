//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.08] Ort::Session::Run
//! ============================================================================
/// Index category: Session Setup
/// Header / Library: <onnxruntime_cxx_api.h> · onnxruntime shared library

//! Signature / Prototype
/// std::vector<Value> Run(const RunOptions& options, const char* const* input_names, const Value* input_values, size_t input_count, const char* const* output_names, size_t output_count);

//! Definition and cost
/// Executes the graph with named inputs and fetches named results. Runtime allocations and
/// provider transfers can occur.

//! Parameters, return value and failure states
/// Pass matched arrays and counts. Hold referenced tensor buffers through execution.
/// Returns owned result wrappers or throws. Validate shapes, dtype and placement before reading
/// output.

//! Platform and build
/// Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// From the repository root: cmake --build build --target guide_5_03_08
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.03-ONNX-Runtime-C-and-CPP-Bindings/5.03.08-Ort-Session-Run/Example.cpp
