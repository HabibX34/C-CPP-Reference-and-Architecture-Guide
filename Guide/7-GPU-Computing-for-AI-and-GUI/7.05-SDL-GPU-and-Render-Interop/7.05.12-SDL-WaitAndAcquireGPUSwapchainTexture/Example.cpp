//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.12] SDL_WaitAndAcquireGPUSwapchainTexture — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: SDL's GPU backend still requires backend-compatible shader binaries. Encode compute
/// and render passes in order, end each pass, acquire a swapchain texture and submit. Resource
/// bindings, shader metadata and dispatch dimensions must match the compiled shaders.
/// Expected result: A compute pass writes three vertex positions. A graphics pass consumes the
/// same buffer and presents a colored triangle.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/SDL_gpu/main.cpp
/// Platform: Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// Build target: guide_7_05_12

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <vector>

void check(bool ok) {
    if (!ok)
        throw std::runtime_error(SDL_GetError());
}
std::vector<Uint8> load(const std::filesystem::path &file) {
    std::ifstream in(file, std::ios::binary | std::ios::ate);
    const auto size = static_cast<std::streamoff>(in.tellg());
    if (size <= 0 || size > (1 << 20))
        throw std::runtime_error("shader size");
    std::vector<Uint8> bytes(static_cast<std::size_t>(size));
    in.seekg(0);
    if (!in.read(reinterpret_cast<char *>(bytes.data()), size))
        throw std::runtime_error("shader read");
    return bytes;
}
struct Resources {
    SDL_Window *window{};
    SDL_GPUDevice *device{};
    SDL_GPUBuffer *vertices{};
    SDL_GPUShader *vertex{}, *fragment{};
    SDL_GPUComputePipeline *compute{};
    SDL_GPUGraphicsPipeline *render{};
    bool claimed{};
    ~Resources() {
        if (device) {
            SDL_WaitForGPUIdle(device);
            if (render)
                SDL_ReleaseGPUGraphicsPipeline(device, render);
            if (compute)
                SDL_ReleaseGPUComputePipeline(device, compute);
            if (vertex)
                SDL_ReleaseGPUShader(device, vertex);
            if (fragment)
                SDL_ReleaseGPUShader(device, fragment);
            if (vertices)
                SDL_ReleaseGPUBuffer(device, vertices);
            if (claimed)
                SDL_ReleaseWindowFromGPUDevice(device, window);
            /// [7.05.03] SDL_DestroyGPUDevice: Releases an SDL GPU device after GPU work and dependent
            /// resources are handled.
            SDL_DestroyGPUDevice(device);
        }
        if (window)
            SDL_DestroyWindow(window);
        SDL_Quit();
    }
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) try {
    if (argc != 3)
        return 2;
    const auto mode = std::string_view(argv[1]);
    const bool metal = mode == "metal";
    if (!metal && mode != "vulkan")
        return 2;
    const auto root = std::filesystem::path(argv[2]);
    Resources r;
    check(SDL_Init(SDL_INIT_VIDEO));
    r.window = SDL_CreateWindow("Compute feeds the render pass", 800, 600, SDL_WINDOW_RESIZABLE);
    check(r.window != nullptr);
    const auto format = metal ? SDL_GPU_SHADERFORMAT_MSL : SDL_GPU_SHADERFORMAT_SPIRV;
    /// [7.05.01] SDL_CreateGPUDevice: Chooses and creates an SDL GPU backend compatible with supplied
    /// shader formats.
    r.device = SDL_CreateGPUDevice(format, true, metal ? "metal" : "vulkan");
    check(r.device != nullptr);
    /// [7.05.02] SDL_ClaimWindowForGPUDevice: Associates an SDL window with a device for swapchain
    /// use.
    r.claimed = SDL_ClaimWindowForGPUDevice(r.device, r.window);
    check(r.claimed);

    SDL_GPUBufferCreateInfo buffer{};
    buffer.usage =
        SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_WRITE | SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ;
    buffer.size = 6 * sizeof(float);
    /// [7.05.04] SDL_CreateGPUBuffer: Allocates buffer storage with declared roles such as graphics
    /// read or compute write.
    r.vertices = SDL_CreateGPUBuffer(r.device, &buffer);
    check(r.vertices != nullptr);

    const auto compute_code = load(root / (metal ? "demo.metal" : "demo.comp.spv"));
    SDL_GPUComputePipelineCreateInfo compute{};
    compute.code = compute_code.data();
    compute.code_size = compute_code.size();
    compute.entrypoint = metal ? "ref_compute" : "main";
    compute.format = format;
    compute.num_readwrite_storage_buffers = 1;
    compute.threadcount_x = 3;
    compute.threadcount_y = 1;
    compute.threadcount_z = 1;
    /// [7.05.05] SDL_CreateGPUComputePipeline: Creates compute state from shader bytes, resource
    /// counts and threadgroup dimensions.
    r.compute = SDL_CreateGPUComputePipeline(r.device, &compute);
    check(r.compute != nullptr);

    auto shader = [&](const char *file, const char *entry, SDL_GPUShaderStage stage,
                      Uint32 buffers) {
        const auto bytes = load(root / (metal ? "demo.metal" : file));
        SDL_GPUShaderCreateInfo info{};
        info.code = bytes.data();
        info.code_size = bytes.size();
        info.entrypoint = metal ? entry : "main";
        info.format = format;
        info.stage = stage;
        info.num_storage_buffers = buffers;
        auto *result = SDL_CreateGPUShader(r.device, &info);
        check(result != nullptr);
        return result;
    };
    r.vertex = shader("demo.vert.spv", "ref_vertex", SDL_GPU_SHADERSTAGE_VERTEX, 1);
    r.fragment = shader("demo.frag.spv", "ref_fragment", SDL_GPU_SHADERSTAGE_FRAGMENT, 0);
    SDL_GPUColorTargetDescription color{};
    color.format = SDL_GetGPUSwapchainTextureFormat(r.device, r.window);
    SDL_GPUGraphicsPipelineCreateInfo graphics{};
    graphics.vertex_shader = r.vertex;
    graphics.fragment_shader = r.fragment;
    graphics.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    graphics.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    graphics.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
    graphics.target_info.color_target_descriptions = &color;
    graphics.target_info.num_color_targets = 1;
    /// [7.05.06] SDL_CreateGPUGraphicsPipeline: Creates fixed graphics state for the shaders and
    /// compatible target formats.
    r.render = SDL_CreateGPUGraphicsPipeline(r.device, &graphics);
    check(r.render != nullptr);

    bool running = true;
    while (running) {
        SDL_Event e{};
        while (SDL_PollEvent(&e))
            if (e.type == SDL_EVENT_QUIT || e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
                running = false;
        if (!running)
            break;
        /// [7.05.07] SDL_AcquireGPUCommandBuffer: Obtains an SDL command buffer for recording and
        /// submission. Thread ownership follows the SDL command-buffer rules.
        auto *command = SDL_AcquireGPUCommandBuffer(r.device);
        check(command != nullptr);
        SDL_GPUTexture *image{};
        //# [7.05.12] SDL_WaitAndAcquireGPUSwapchainTexture: Waits for an available swapchain image, then
        //# attaches it to the command buffer.
        if (!SDL_WaitAndAcquireGPUSwapchainTexture(command, r.window, &image, nullptr, nullptr)) {
            const std::string message = SDL_GetError();
            SDL_CancelGPUCommandBuffer(command);
            throw std::runtime_error(message);
        }
        if (!image) {
            /// [7.05.11] SDL_SubmitGPUCommandBuffer: Queues the recorded command buffer and associated
            /// presentation work when a swapchain texture was acquired.
            check(SDL_SubmitGPUCommandBuffer(command));
            SDL_Delay(16);
            continue;
        }
        SDL_GPUStorageBufferReadWriteBinding output{};
        output.buffer = r.vertices;
        output.cycle = true;
        /// [7.05.08] SDL_BeginGPUComputePass: Begins compute recording and binds read-write storage
        /// targets for the pass.
        auto *cp = SDL_BeginGPUComputePass(command, nullptr, 0, &output, 1);
        if (!cp) {
            const std::string message = SDL_GetError();
            SDL_SubmitGPUCommandBuffer(command);
            throw std::runtime_error(message);
        }
        SDL_BindGPUComputePipeline(cp, r.compute);
        /// [7.05.09] SDL_DispatchGPUCompute: Records compute workgroup dispatch in the active pass.
        SDL_DispatchGPUCompute(cp, 1, 1, 1);
        /// [7.05.10] SDL_EndGPUComputePass: Closes the compute recording scope. Subsequent passes can
        /// consume properly declared resources.
        SDL_EndGPUComputePass(cp);
        SDL_GPUColorTargetInfo target{};
        target.texture = image;
        target.clear_color = {.04f, .06f, .09f, 1.f};
        target.load_op = SDL_GPU_LOADOP_CLEAR;
        target.store_op = SDL_GPU_STOREOP_STORE;
        /// [7.05.13] SDL_BeginGPURenderPass: Begins a render pass with target images and load/store
        /// policy.
        auto *rp = SDL_BeginGPURenderPass(command, &target, 1, nullptr);
        if (!rp) {
            const std::string message = SDL_GetError();
            SDL_SubmitGPUCommandBuffer(command);
            throw std::runtime_error(message);
        }
        SDL_BindGPUGraphicsPipeline(rp, r.render);
        SDL_BindGPUVertexStorageBuffers(rp, 0, &r.vertices, 1);
        SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0);
        /// [7.05.14] SDL_EndGPURenderPass: Closes the render pass and its recording lifetime.
        SDL_EndGPURenderPass(rp);
        check(SDL_SubmitGPUCommandBuffer(command));
    }
    return 0;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
