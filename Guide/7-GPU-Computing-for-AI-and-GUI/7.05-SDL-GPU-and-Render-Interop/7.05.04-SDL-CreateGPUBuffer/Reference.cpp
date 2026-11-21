//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.04] SDL_CreateGPUBuffer
//! ============================================================================
/// Index category: Buffers and Pipelines
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// SDL_GPUBuffer* SDL_CreateGPUBuffer(SDL_GPUDevice* device, const SDL_GPUBufferCreateInfo* createinfo);

//! Definition and cost
/// Allocates buffer storage with declared roles such as graphics read or compute write.

//! Parameters, return value and failure states
/// Specify all intended usages and validated byte length. Match shader resource and binding
/// semantics.
/// Returns a buffer or null. Release through the owning device.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_04
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.04-SDL-CreateGPUBuffer/Example.cpp
