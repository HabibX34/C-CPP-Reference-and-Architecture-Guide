//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.14] SDL_EndGPURenderPass
//! ============================================================================
/// Index category: Swapchain and Render
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// void SDL_EndGPURenderPass(SDL_GPURenderPass* render_pass);

//! Definition and cost
/// Closes the render pass and its recording lifetime.

//! Parameters, return value and failure states
/// Pass the active render pass. Keep dependent resources alive through execution.
/// Returns void. The pass pointer is no longer usable.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_14
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.14-SDL-EndGPURenderPass/Example.cpp
