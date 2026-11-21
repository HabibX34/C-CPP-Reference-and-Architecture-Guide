//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! GPU Computing for AI and GUI
//! ============================================================================
/// Architecture notes and reading order
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Start with a Known GEMM
/// Define M, K and N, row-major strides, element precision and a scalar reference. Test shapes not
/// divisible by the tile size. Allocate and initialize buffers, upload, dispatch, synchronize and
/// compare against the reference before timing. Measure upload, kernel, readback and end-to-end
/// latency separately. Report batch sizes, dtype, compiler and device. Small workloads can be
/// dominated by submission and transfer latency.
///
/// CUDA illustrates workgroup tiling with shared memory and compares cuBLAS under its column-major
/// layout. Vulkan uses a storage buffer, descriptors, push constants and synchronization2 to make
/// compute writes visible to the CPU before the fence-backed readback. The WSI component separates
/// acquired-image availability from render completion and presentation retirement. Metal
/// demonstrates an MSL kernel and tuned MPS using explicit row strides and a shared event.
///

//! Compute and Graphics on One Device
/// Choose a backend by probing driver, compute, presentation, shader format and resource-sharing
/// support. SDL GPU's example records compute first and graphics second, then presents the borrowed
/// swapchain image with submission. Resource usage flags and binding layout must agree with the
/// shader. Metal and SPIR-V packages use different shader conventions. Reserve storage per
/// in-flight frame or cycle only when the backend's rules preserve correct data. If the inference
/// provider owns a different device or incompatible allocation, use an explicit staged copy and a
/// measured completion boundary.
///
/// Keep model workers off the UI thread. Use a bounded frame queue, preserve the newest usable
/// result and hold device resources until GPU and presentation consumers retire. For Vulkan use
/// per-image render-finished semaphores or an appropriate explicit presentation-completion
/// extension. On device loss, stop admitting work, invalidate the resource generation, recreate
/// queues and swapchain, rebuild backend resources and reupload pinned model data as appropriate.
/// Keep a smaller CPU workload available when an accelerator is absent.
///
/// NVIDIA CUDA Runtime memory API
/// https://docs.nvidia.com/cuda/cuda-runtime-api/group__CUDART__MEMORY.html
/// NVIDIA cuBLAS GEMM reference
/// https://docs.nvidia.com/cuda/cublas/index.html
/// Vulkan synchronization2 submission
/// https://docs.vulkan.org/refpages/latest/refpages/source/vkQueueSubmit2.html
/// Vulkan swapchain semaphore reuse
/// https://docs.vulkan.org/guide/latest/swapchain_semaphore_reuse.html
/// Vulkan portability enumeration
/// https://docs.vulkan.org/refpages/latest/refpages/source/VK_KHR_portability_enumeration.html
/// Apple Metal compute walkthrough
/// https://developer.apple.com/documentation/metal/performing-calculations-on-a-gpu
/// SDL GPU shader binding layouts
/// https://wiki.libsdl.org/SDL3/SDL_CreateGPUComputePipeline
