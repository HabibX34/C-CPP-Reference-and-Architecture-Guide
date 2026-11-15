//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.03] SDL_DestroyGPUDevice
//! ============================================================================
/// Index category: Device and Window
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// void SDL_DestroyGPUDevice(SDL_GPUDevice* device);

//! Definition and cost
/// Releases an SDL GPU device after GPU work and dependent resources are handled.

//! Parameters, return value and failure states
/// Pass the owning device. Quiesce submissions and release claimed windows first.
/// Returns void.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_03
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.03-SDL-DestroyGPUDevice/Example.cpp
