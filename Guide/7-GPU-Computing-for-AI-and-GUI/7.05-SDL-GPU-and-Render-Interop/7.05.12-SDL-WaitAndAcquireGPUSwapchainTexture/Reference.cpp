//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.12] SDL_WaitAndAcquireGPUSwapchainTexture
//! ============================================================================
/// Index category: Swapchain and Render
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// bool SDL_WaitAndAcquireGPUSwapchainTexture(SDL_GPUCommandBuffer* command_buffer, SDL_Window* window, SDL_GPUTexture** swapchain_texture, Uint32* swapchain_texture_width, Uint32* swapchain_texture_height);

//! Definition and cost
/// Waits for an available swapchain image, then attaches it to the command buffer.

//! Parameters, return value and failure states
/// Pass the claimed window and output pointers on the permitted thread. A null texture can occur
/// when presentation is unavailable.
/// Returns bool. The returned image is borrowed and presented by submission.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_12
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.12-SDL-WaitAndAcquireGPUSwapchainTexture/Example.cpp
