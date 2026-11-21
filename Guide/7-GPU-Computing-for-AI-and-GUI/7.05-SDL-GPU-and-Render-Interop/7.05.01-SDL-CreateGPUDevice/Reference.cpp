//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.01] SDL_CreateGPUDevice
//! ============================================================================
/// Index category: Device and Window
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// SDL_GPUDevice* SDL_CreateGPUDevice(SDL_GPUShaderFormat format_flags, bool debug_mode, const char* name);

//! Definition and cost
/// Chooses and creates an SDL GPU backend compatible with supplied shader formats.

//! Parameters, return value and failure states
/// Pass actual packaged formats, debug choice and optional driver name. Drivers differ by
/// platform.
/// Returns a device or null with SDL error.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_01
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.01-SDL-CreateGPUDevice/Example.cpp
