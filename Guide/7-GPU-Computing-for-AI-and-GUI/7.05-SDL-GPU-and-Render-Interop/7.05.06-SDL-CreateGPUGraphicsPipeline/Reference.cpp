//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.06] SDL_CreateGPUGraphicsPipeline
//! ============================================================================
/// Index category: Buffers and Pipelines
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// SDL_GPUGraphicsPipeline* SDL_CreateGPUGraphicsPipeline(SDL_GPUDevice* device, const SDL_GPUGraphicsPipelineCreateInfo* createinfo);

//! Definition and cost
/// Creates fixed graphics state for the shaders and compatible target formats.

//! Parameters, return value and failure states
/// Supply stage shaders, topology and target format matching the swapchain or offscreen image.
/// Returns a pipeline or null. Recreate when required target compatibility changes.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_06
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.06-SDL-CreateGPUGraphicsPipeline/Example.cpp
