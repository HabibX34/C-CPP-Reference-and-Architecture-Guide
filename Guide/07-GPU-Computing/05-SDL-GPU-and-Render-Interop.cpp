//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.05] SDL GPU and Render Interop
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Device and Window

//! ================================================================
//! [7.05.01] SDL_CreateGPUDevice
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// SDL_GPUDevice* SDL_CreateGPUDevice(SDL_GPUShaderFormat format_flags, bool debug_mode, const char* name);
///
//! Core Definition
/// Chooses and creates an SDL GPU backend compatible with supplied shader formats.
//! Parameters and Return Value
/// Pass actual packaged formats, debug choice and optional driver name. Drivers differ by platform.
/// Returns a device or null with SDL error.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp

//! ================================================================
//! [7.05.02] SDL_ClaimWindowForGPUDevice
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// bool SDL_ClaimWindowForGPUDevice(SDL_GPUDevice* device, SDL_Window* window);
///
//! Core Definition
/// Associates an SDL window with a device for swapchain use.
//! Parameters and Return Value
/// Pass a live window on its owning thread and a compatible device. Release the window from the
/// device before teardown.
/// Returns bool.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp

//! ================================================================
//! [7.05.03] SDL_DestroyGPUDevice
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// void SDL_DestroyGPUDevice(SDL_GPUDevice* device);
///
//! Core Definition
/// Releases an SDL GPU device after GPU work and dependent resources are handled.
//! Parameters and Return Value
/// Pass the owning device. Quiesce submissions and release claimed windows first.
/// Returns void.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp

//! Buffers and Pipelines

//! ================================================================
//! [7.05.04] SDL_CreateGPUBuffer
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// SDL_GPUBuffer* SDL_CreateGPUBuffer(SDL_GPUDevice* device, const SDL_GPUBufferCreateInfo* createinfo);
///
//! Core Definition
/// Allocates buffer storage with declared roles such as graphics read or compute write.
//! Parameters and Return Value
/// Specify all intended usages and validated byte length. Match shader resource and binding
/// semantics.
/// Returns a buffer or null. Release through the owning device.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp

//! ================================================================
//! [7.05.05] SDL_CreateGPUComputePipeline
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// SDL_GPUComputePipeline* SDL_CreateGPUComputePipeline(SDL_GPUDevice* device, const SDL_GPUComputePipelineCreateInfo* createinfo);
///
//! Core Definition
/// Creates compute state from shader bytes, resource counts and threadgroup dimensions.
//! Parameters and Return Value
/// Match format, entry point, declared counts and backend binding layout.
/// Returns a pipeline or null. Keep shader bytes valid for creation.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp

//! ================================================================
//! [7.05.06] SDL_CreateGPUGraphicsPipeline
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// SDL_GPUGraphicsPipeline* SDL_CreateGPUGraphicsPipeline(SDL_GPUDevice* device, const SDL_GPUGraphicsPipelineCreateInfo* createinfo);
///
//! Core Definition
/// Creates fixed graphics state for the shaders and compatible target formats.
//! Parameters and Return Value
/// Supply stage shaders, topology and target format matching the swapchain or offscreen image.
/// Returns a pipeline or null. Recreate when required target compatibility changes.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp

//! Compute Submission

//! ================================================================
//! [7.05.07] SDL_AcquireGPUCommandBuffer
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// SDL_GPUCommandBuffer* SDL_AcquireGPUCommandBuffer(SDL_GPUDevice* device);
///
//! Core Definition
/// Obtains an SDL command buffer for recording and submission. Thread ownership follows the SDL
/// command-buffer rules.
//! Parameters and Return Value
/// Acquire from a live device. End passes and submit or cancel as documented.
/// Returns an opaque command buffer or null.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp

//! ================================================================
//! [7.05.08] SDL_BeginGPUComputePass
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// SDL_GPUComputePass* SDL_BeginGPUComputePass(SDL_GPUCommandBuffer* command_buffer, const SDL_GPUStorageTextureReadWriteBinding* storage_texture_bindings, Uint32 num_storage_texture_bindings, const SDL_GPUStorageBufferReadWriteBinding* storage_buffer_bindings, Uint32 num_storage_buffer_bindings);
///
//! Core Definition
/// Begins compute recording and binds read-write storage targets for the pass.
//! Parameters and Return Value
/// Supply matching bindings and count. Choose cycling deliberately for in-flight resource reuse.
/// Returns a pass handle used until end. End it before beginning another pass.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp

//! ================================================================
//! [7.05.09] SDL_DispatchGPUCompute
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// void SDL_DispatchGPUCompute(SDL_GPUComputePass* compute_pass, Uint32 groupcount_x, Uint32 groupcount_y, Uint32 groupcount_z);
///
//! Core Definition
/// Records compute workgroup dispatch in the active pass.
//! Parameters and Return Value
/// Bind a compatible pipeline and resources. Group counts multiply the pipeline's threadgroup size.
/// Returns void. Output becomes available according to pass ordering and access contracts.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp

//! Compute Lifecycle

//! ================================================================
//! [7.05.10] SDL_EndGPUComputePass
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// void SDL_EndGPUComputePass(SDL_GPUComputePass* compute_pass);
///
//! Core Definition
/// Closes the compute recording scope. Subsequent passes can consume properly declared resources.
//! Parameters and Return Value
/// Pass the active compute pass. Use separate passes for work with dependencies.
/// Returns void. The pass handle is invalid after end.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp

//! ================================================================
//! [7.05.11] SDL_SubmitGPUCommandBuffer
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// bool SDL_SubmitGPUCommandBuffer(SDL_GPUCommandBuffer* command_buffer);
///
//! Core Definition
/// Queues the recorded command buffer and associated presentation work when a swapchain texture was
/// acquired.
//! Parameters and Return Value
/// End all active passes and submit on the allowed thread. Use fence acquisition for a host
/// completion dependency.
/// Returns bool. Do not keep using a submitted command-buffer handle.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp

//! Swapchain and Render

//! ================================================================
//! [7.05.12] SDL_WaitAndAcquireGPUSwapchainTexture
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// bool SDL_WaitAndAcquireGPUSwapchainTexture(SDL_GPUCommandBuffer* command_buffer, SDL_Window* window, SDL_GPUTexture** swapchain_texture, Uint32* swapchain_texture_width, Uint32* swapchain_texture_height);
///
//! Core Definition
/// Waits for an available swapchain image, then attaches it to the command buffer.
//! Parameters and Return Value
/// Pass the claimed window and output pointers on the permitted thread. A null texture can occur
/// when presentation is unavailable.
/// Returns bool. The returned image is borrowed and presented by submission.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp

//! ================================================================
//! [7.05.13] SDL_BeginGPURenderPass
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// SDL_GPURenderPass* SDL_BeginGPURenderPass(SDL_GPUCommandBuffer* command_buffer, const SDL_GPUColorTargetInfo* color_target_infos, Uint32 num_color_targets, const SDL_GPUDepthStencilTargetInfo* depth_stencil_target_info);
///
//! Core Definition
/// Begins a render pass with target images and load/store policy.
//! Parameters and Return Value
/// Pass valid target descriptions and optional depth/stencil state. Match pipeline target formats.
/// Returns a render pass handle. End before submitting.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp

//! ================================================================
//! [7.05.14] SDL_EndGPURenderPass
/// Header / Library  <SDL3/SDL_gpu.h> · SDL3::SDL3
///
//! Signature / Prototype
/// void SDL_EndGPURenderPass(SDL_GPURenderPass* render_pass);
///
//! Core Definition
/// Closes the render pass and its recording lifetime.
//! Parameters and Return Value
/// Pass the active render pass. Keep dependent resources alive through execution.
/// Returns void. The pass pointer is no longer usable.
//# Complete example  Guide/Examples/SDL_gpu/main.cpp
