//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! ONNX C API and CPU or provider tensor execution
//! ============================================================================
/// Target  Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The generated model returns its four input floats through normal Run and I/O binding. Provider
/// flags require matching build exports, headers and runtime libraries.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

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
    std::unique_ptr<OrtStatus, decltype(api.ReleaseStatus)> status(raw, api.ReleaseStatus);
    throw std::runtime_error(api.GetErrorMessage(status.get()));
}
Ort::SessionOptions options(const OrtApi &api, std::string_view provider) {
    Ort::SessionOptions result;
    if (provider == "cpu")
        return result;
#ifdef CCREF_CUDA
    if (provider == "cuda") {
        OrtCUDAProviderOptions cuda{};
        cuda.device_id = 0;
        result.AppendExecutionProvider_CUDA(cuda);
        return result;
    }
#endif
#ifdef CCREF_DML
    if (provider == "dml") {
        result.DisableMemPattern().SetExecutionMode(ExecutionMode::ORT_SEQUENTIAL);
        check_status(api, OrtSessionOptionsAppendExecutionProvider_DML(result, 0));
        return result;
    }
#endif
#ifdef CCREF_COREML
    if (provider == "coreml") {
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
    const auto *data = output.GetTensorData<float>();
    for (std::size_t i = 0; i < expected.size(); ++i)
        if (data[i] != expected[i])
            throw std::runtime_error("identity fixture");
}
int main(int argc, char **argv) try {
    if (argc < 2 || argc > 3)
        return 2;
    const auto *base = OrtGetApiBase();
    const auto *api = base ? base->GetApi(ORT_API_VERSION) : nullptr;
    if (!api)
        throw std::runtime_error("ONNX Runtime API version mismatch");
    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "identity");
    const auto session_options = options(*api, argc == 3 ? argv[2] : "cpu");
    const auto model = std::filesystem::path(argv[1]);
    Ort::Session session(env, model.c_str(), session_options);
    auto memory = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
    std::array<float, 4> samples{2.f, 3.f, 5.f, 7.f};
    constexpr std::array<int64_t, 2> shape{1, 4};
    auto x = Ort::Value::CreateTensor<float>(memory, samples.data(), samples.size(), shape.data(),
                                             shape.size());
    constexpr const char *input[]{"x"};
    constexpr const char *output[]{"y"};
    Ort::RunOptions run;
    const auto fetched = session.Run(run, input, &x, 1, output, 1);
    validate(fetched.at(0), samples);

    Ort::IoBinding binding(session);
    binding.BindInput("x", x);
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
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
