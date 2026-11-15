//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.02] SDL_ClaimWindowForGPUDevice
//! ============================================================================
/// Index category: Device and Window
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// bool SDL_ClaimWindowForGPUDevice(SDL_GPUDevice* device, SDL_Window* window);

//! Definition and cost
/// Associates an SDL window with a device for swapchain use.

//! Parameters, return value and failure states
/// Pass a live window on its owning thread and a compatible device. Release the window from the
/// device before teardown.
/// Returns bool.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_02
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.02-SDL-ClaimWindowForGPUDevice/Example.cpp
