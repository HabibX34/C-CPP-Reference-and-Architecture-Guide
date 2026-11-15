//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.09] SDL_DispatchGPUCompute
//! ============================================================================
/// Index category: Compute Submission
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// void SDL_DispatchGPUCompute(SDL_GPUComputePass* compute_pass, Uint32 groupcount_x, Uint32 groupcount_y, Uint32 groupcount_z);

//! Definition and cost
/// Records compute workgroup dispatch in the active pass.

//! Parameters, return value and failure states
/// Bind a compatible pipeline and resources. Group counts multiply the pipeline's threadgroup
/// size.
/// Returns void. Output becomes available according to pass ordering and access contracts.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_09
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.09-SDL-DispatchGPUCompute/Example.cpp
