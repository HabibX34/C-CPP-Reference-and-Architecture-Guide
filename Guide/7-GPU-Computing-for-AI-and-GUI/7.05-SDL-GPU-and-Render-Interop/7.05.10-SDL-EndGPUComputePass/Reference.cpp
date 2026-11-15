//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.10] SDL_EndGPUComputePass
//! ============================================================================
/// Index category: Compute Lifecycle
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// void SDL_EndGPUComputePass(SDL_GPUComputePass* compute_pass);

//! Definition and cost
/// Closes the compute recording scope. Subsequent passes can consume properly declared resources.

//! Parameters, return value and failure states
/// Pass the active compute pass. Use separate passes for work with dependencies.
/// Returns void. The pass handle is invalid after end.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_10
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.10-SDL-EndGPUComputePass/Example.cpp
