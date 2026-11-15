//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.13] SDL_BeginGPURenderPass
//! ============================================================================
/// Index category: Swapchain and Render
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// SDL_GPURenderPass* SDL_BeginGPURenderPass(SDL_GPUCommandBuffer* command_buffer, const SDL_GPUColorTargetInfo* color_target_infos, Uint32 num_color_targets, const SDL_GPUDepthStencilTargetInfo* depth_stencil_target_info);

//! Definition and cost
/// Begins a render pass with target images and load/store policy.

//! Parameters, return value and failure states
/// Pass valid target descriptions and optional depth/stencil state. Match pipeline target
/// formats.
/// Returns a render pass handle. End before submitting.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_13
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.13-SDL-BeginGPURenderPass/Example.cpp
