//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.11] SDL_SubmitGPUCommandBuffer
//! ============================================================================
/// Index category: Compute Lifecycle
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// bool SDL_SubmitGPUCommandBuffer(SDL_GPUCommandBuffer* command_buffer);

//! Definition and cost
/// Queues the recorded command buffer and associated presentation work when a swapchain texture
/// was acquired.

//! Parameters, return value and failure states
/// End all active passes and submit on the allowed thread. Use fence acquisition for a host
/// completion dependency.
/// Returns bool. Do not keep using a submitted command-buffer handle.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_11
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.11-SDL-SubmitGPUCommandBuffer/Example.cpp
