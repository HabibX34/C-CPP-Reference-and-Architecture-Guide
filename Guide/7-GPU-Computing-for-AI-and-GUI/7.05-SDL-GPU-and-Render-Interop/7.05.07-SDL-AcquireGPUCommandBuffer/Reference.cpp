//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.07] SDL_AcquireGPUCommandBuffer
//! ============================================================================
/// Index category: Compute Submission
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// SDL_GPUCommandBuffer* SDL_AcquireGPUCommandBuffer(SDL_GPUDevice* device);

//! Definition and cost
/// Obtains an SDL command buffer for recording and submission. Thread ownership follows the SDL
/// command-buffer rules.

//! Parameters, return value and failure states
/// Acquire from a live device. End passes and submit or cancel as documented.
/// Returns an opaque command buffer or null.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_07
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.07-SDL-AcquireGPUCommandBuffer/Example.cpp
