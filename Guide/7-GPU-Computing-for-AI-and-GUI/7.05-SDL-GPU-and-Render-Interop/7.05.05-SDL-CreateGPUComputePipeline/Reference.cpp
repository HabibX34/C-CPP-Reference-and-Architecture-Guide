//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.05] SDL_CreateGPUComputePipeline
//! ============================================================================
/// Index category: Buffers and Pipelines
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// SDL_GPUComputePipeline* SDL_CreateGPUComputePipeline(SDL_GPUDevice* device, const SDL_GPUComputePipelineCreateInfo* createinfo);

//! Definition and cost
/// Creates compute state from shader bytes, resource counts and threadgroup dimensions.

//! Parameters, return value and failure states
/// Match format, entry point, declared counts and backend binding layout.
/// Returns a pipeline or null. Keep shader bytes valid for creation.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_05
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.05-SDL-CreateGPUComputePipeline/Example.cpp
