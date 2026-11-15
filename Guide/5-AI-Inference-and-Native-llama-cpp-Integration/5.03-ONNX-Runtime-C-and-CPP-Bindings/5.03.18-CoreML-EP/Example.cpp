//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.03.18] CoreML EP — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: The array backing a non-owning tensor must outlive Run. Shape, element count, dtype
/// and memory location are separate contracts. CPU is the default provider; CUDA, DirectML and
/// CoreML branches require matching enabled provider libraries.
/// Expected result: The generated model returns its four input floats through normal Run and I/O
/// binding. Provider flags require matching build exports, headers and runtime libraries.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/onnx_inference/main.cpp
/// Platform: Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// Build target: guide_5_03_18
/// Required build switch: CCREF_COREML

#include <onnxruntime_cxx_api.h>
#ifdef CCREF_DML
#include <dml_provider_factory.h>
#endif
#ifdef CCREF_COREML
#include <coreml_provider_factory.h>
#endif
#include <array>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <vector>

void check_status(const OrtApi &api, OrtStatus *raw) {
    if (!raw)
        return;
    /// [5.03.04] OrtApi::ReleaseStatus: Releases a status object returned by a failed API call.
    std::unique_ptr<OrtStatus, decltype(api.ReleaseStatus)> status(raw, api.ReleaseStatus);
    /// [5.03.03] OrtApi::GetErrorMessage: Returns the diagnostic string stored inside an OrtStatus.
    throw std::runtime_error(api.GetErrorMessage(status.get()));
}
/// [5.03.06] Ort::SessionOptions: Holds graph, threading and execution-provider configuration for
/// session construction.
Ort::SessionOptions options(const OrtApi &api, std::string_view provider) {
    Ort::SessionOptions result;
    if (provider == "cpu")
        return result;
#ifdef CCREF_CUDA
    if (provider == "cuda") {
        OrtCUDAProviderOptions cuda{};
        cuda.device_id = 0;
        /// [5.03.16] CUDA EP: Adds NVIDIA CUDA execution for supported graph partitions. Host and GPU
        /// package versions must match.
        result.AppendExecutionProvider_CUDA(cuda);
        return result;
    }
#endif
#ifdef CCREF_DML
    if (provider == "dml") {
        result.DisableMemPattern().SetExecutionMode(ExecutionMode::ORT_SEQUENTIAL);
        /// [5.03.17] DirectML EP: Adds DirectML execution on a compatible Windows adapter. Provider
        /// settings have restrictions on session execution and memory patterns.
        check_status(api, OrtSessionOptionsAppendExecutionProvider_DML(result, 0));
        return result;
    }
#endif
#ifdef CCREF_COREML
    if (provider == "coreml") {
        //# [5.03.18] CoreML EP: Adds Core ML execution for compatible Apple platforms and graph
        //# partitions. Actual hardware use depends on the provider and compute-unit policy.
        check_status(api, OrtSessionOptionsAppendExecutionProvider_CoreML(result, 0));
        return result;
    }
#endif
    (void)api;
    throw std::invalid_argument("provider was not enabled in this build");
}
void validate(const Ort::Value &output, const std::array<float, 4> &expected) {
    const auto info = output.GetTensorTypeAndShapeInfo();
    if (info.GetElementType() != ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT ||
        info.GetShape() != std::vector<int64_t>{1, 4} ||
        output.GetTensorMemoryInfo().GetDeviceType() != OrtMemoryInfoDeviceType_CPU)
        throw std::runtime_error("output contract");
    /// [5.03.11] Ort::Value::GetTensorData: Borrows the backing pointer of a tensor value. The typed
    /// helper does not perform a general dtype conversion.
    const auto *data = output.GetTensorData<float>();
    for (std::size_t i = 0; i < expected.size(); ++i)
        if (data[i] != expected[i])
            throw std::runtime_error("identity fixture");
}
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) try {
    if (argc < 2 || argc > 3)
        return 2;
    /// [5.03.01] OrtGetApiBase: Obtains the stable base entry point for versioned ONNX Runtime API
    /// tables.
    const auto *base = OrtGetApiBase();
    /// [5.03.02] OrtApiBase::GetApi: Negotiates access to a particular C API table layout.
    const auto *api = base ? base->GetApi(ORT_API_VERSION) : nullptr;
    if (!api)
        throw std::runtime_error("ONNX Runtime API version mismatch");
    /// [5.03.05] Ort::Env: Provides runtime environment and logging state shared by sessions.
    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "identity");
    const auto session_options = options(*api, argc == 3 ? argv[2] : "cpu");
    const auto model = std::filesystem::path(argv[1]);
    /// [5.03.07] Ort::Session: Loads a model and builds an executable graph/session using the
    /// configured providers.
    Ort::Session session(env, model.c_str(), session_options);
    /// [5.03.09] Ort::MemoryInfo::CreateCpu: Constructs memory-placement metadata for CPU tensors. It
    /// does not allocate the tensor's storage.
    /// [5.03.15] CPU EP: Executes supported kernels on the host. It commonly serves as fallback for
    /// nodes that an accelerated provider does not take.
    auto memory = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
    std::array<float, 4> samples{2.f, 3.f, 5.f, 7.f};
    constexpr std::array<int64_t, 2> shape{1, 4};
    /// [5.03.10] Ort::Value::CreateTensor: Wraps an existing typed buffer as a tensor using declared
    /// shape and memory placement.
    auto x = Ort::Value::CreateTensor<float>(memory, samples.data(), samples.size(), shape.data(),
                                             shape.size());
    constexpr const char *input[]{"x"};
    constexpr const char *output[]{"y"};
    Ort::RunOptions run;
    /// [5.03.08] Ort::Session::Run: Executes the graph with named inputs and fetches named results.
    /// Runtime allocations and provider transfers can occur.
    const auto fetched = session.Run(run, input, &x, 1, output, 1);
    validate(fetched.at(0), samples);

    /// [5.03.12] Ort::IoBinding: Associates prebound inputs and output placement with a session. It
    /// can avoid avoidable host/device copies.
    Ort::IoBinding binding(session);
    /// [5.03.13] Ort::IoBinding::BindInput: Binds a named input tensor to the execution. Runtime
    /// copies can still occur if provider placement differs.
    binding.BindInput("x", x);
    /// [5.03.14] Ort::IoBinding::BindOutput: Requests output allocation in the given memory
    /// placement. Another overload binds a concrete output Value.
    binding.BindOutput("y", memory);
    session.Run(run, binding);
    const auto bound = binding.GetOutputValues();
    validate(bound.at(0), samples);

    /// A separate successful C API allocation with its matching release.
    OrtRunOptions *probe = nullptr;
    check_status(*api, api->CreateRunOptions(&probe));
    api->ReleaseRunOptions(probe);
    try {
        check_status(*api, api->CreateStatus(ORT_INVALID_ARGUMENT, "fixture error"));
        return 1;
    } catch (const std::runtime_error &error) {
        return std::string_view(error.what()) == "fixture error" ? 0 : 1;
    }
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
