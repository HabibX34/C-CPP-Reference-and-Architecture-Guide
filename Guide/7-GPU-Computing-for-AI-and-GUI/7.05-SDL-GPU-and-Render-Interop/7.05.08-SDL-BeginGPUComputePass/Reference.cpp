//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05.08] SDL_BeginGPUComputePass
//! ============================================================================
/// Index category: Compute Submission
/// Header / Library: <SDL3/SDL_gpu.h> · SDL3::SDL3

//! Signature / Prototype
/// SDL_GPUComputePass* SDL_BeginGPUComputePass(SDL_GPUCommandBuffer* command_buffer, const SDL_GPUStorageTextureReadWriteBinding* storage_texture_bindings, Uint32 num_storage_texture_bindings, const SDL_GPUStorageBufferReadWriteBinding* storage_buffer_bindings, Uint32 num_storage_buffer_bindings);

//! Definition and cost
/// Begins compute recording and binds read-write storage targets for the pass.

//! Parameters, return value and failure states
/// Supply matching bindings and count. Choose cycling deliberately for in-flight resource reuse.
/// Returns a pass handle used until end. End it before beginning another pass.

//! Platform and build
/// Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support
/// From the repository root: cmake --build build --target guide_7_05_08
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.05-SDL-GPU-and-Render-Interop/7.05.08-SDL-BeginGPUComputePass/Example.cpp
