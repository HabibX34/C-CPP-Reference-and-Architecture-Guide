//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03] Vulkan Compute on Windows and Linux
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Instance and Device

//! ================================================================
//! [7.03.01] vkCreateInstance
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkCreateInstance(const VkInstanceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkInstance* pInstance);
///
//! Core Definition
/// Creates an instance with chosen API version, extensions and layers.
//! Parameters and Return Value
/// Pass complete creation info, optional callbacks and output handle. Query extensions before
/// enabling them.
/// Returns VkResult and an instance on success.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! ================================================================
//! [7.03.02] vkEnumeratePhysicalDevices
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkEnumeratePhysicalDevices(VkInstance instance, uint32_t* pPhysicalDeviceCount, VkPhysicalDevice* pPhysicalDevices);
///
//! Core Definition
/// Enumerates devices exposed through the instance and enabled portability policy.
//! Parameters and Return Value
/// Use a count query followed by a fill call. Requery if enumeration returns VK_INCOMPLETE.
/// Returns VkResult. A successful zero count means no exposed device.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! ================================================================
//! [7.03.03] vkCreateDevice
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkCreateDevice(VkPhysicalDevice physicalDevice, const VkDeviceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDevice* pDevice);
///
//! Core Definition
/// Creates a logical device with selected queues, extensions and enabled features.
//! Parameters and Return Value
/// Pass supported queue families and feature structs. Query synchronization2 support before
/// enabling it.
/// Returns VkResult. Queue handles are retrieved from the created device.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! Buffers and Memory

//! ================================================================
//! [7.03.04] vkCreateBuffer
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkCreateBuffer(VkDevice device, const VkBufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBuffer* pBuffer);
///
//! Core Definition
/// Creates a buffer object describing size, usage and sharing. Its memory is supplied separately.
//! Parameters and Return Value
/// Pass valid usage flags and size. Choose storage-buffer usage for the compute shader.
/// Returns VkResult and an unbound buffer.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! ================================================================
//! [7.03.05] vkGetBufferMemoryRequirements
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR void VKAPI_CALL vkGetBufferMemoryRequirements(VkDevice device, VkBuffer buffer, VkMemoryRequirements* pMemoryRequirements);
///
//! Core Definition
/// Obtains required allocation size, alignment and compatible memory-type bitmask.
//! Parameters and Return Value
/// Pass a created buffer and writable requirements. Select a type using both the mask and requested
/// properties.
/// Fills the requirements. Buffer size alone can be smaller than required allocation size.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! ================================================================
//! [7.03.06] vkAllocateMemory
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkAllocateMemory(VkDevice device, const VkMemoryAllocateInfo* pAllocateInfo, const VkAllocationCallbacks* pAllocator, VkDeviceMemory* pMemory);
///
//! Core Definition
/// Allocates a Vulkan memory object from a selected type. Real applications commonly suballocate
/// blocks.
//! Parameters and Return Value
/// Choose a compatible memory type and size. Account for heap pressure and allocation-count limits.
/// Returns VkResult and allocation on success.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! ================================================================
//! [7.03.07] vkBindBufferMemory
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkBindBufferMemory(VkDevice device, VkBuffer buffer, VkDeviceMemory memory, VkDeviceSize memoryOffset);
///
//! Core Definition
/// Binds a buffer's backing range within a memory allocation.
//! Parameters and Return Value
/// Use compatible allocation, aligned offset and sufficient size. Preserve memory until the buffer
/// is released.
/// Returns VkResult.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! Compute Setup

//! ================================================================
//! [7.03.08] vkCreateShaderModule
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkCreateShaderModule(VkDevice device, const VkShaderModuleCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkShaderModule* pShaderModule);
///
//! Core Definition
/// Creates a module from SPIR-V words. Pipeline creation then selects its stage and entry point.
//! Parameters and Return Value
/// Pass valid SPIR-V and byte size divisible by four. Compile and validate against the intended
/// Vulkan environment.
/// Returns VkResult and a module handle on success.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! ================================================================
//! [7.03.09] vkCreateDescriptorSetLayout
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorSetLayout(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorSetLayout* pSetLayout);
///
//! Core Definition
/// Declares descriptor bindings, types and stage visibility. The pipeline layout must match shader
/// declarations.
//! Parameters and Return Value
/// Pass compatible binding descriptions and flags. Update concrete resources through a descriptor
/// set.
/// Returns VkResult and the layout handle.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! ================================================================
//! [7.03.10] vkCreateComputePipelines
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkCreateComputePipelines(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkComputePipelineCreateInfo* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines);
///
//! Core Definition
/// Builds compute pipeline state from stage and pipeline layout. Driver compilation can incur
/// startup latency.
//! Parameters and Return Value
/// Supply valid arrays, entry point, layouts and optional cache. Capture failure and release any
/// successful handles.
/// Returns VkResult and pipeline handles for successful outputs.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! Dispatch and Synchronization

//! ================================================================
//! [7.03.11] vkCmdBindPipeline
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR void VKAPI_CALL vkCmdBindPipeline(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline);
///
//! Core Definition
/// Records a pipeline binding in an active command buffer. It selects state for later dispatches at
/// the bind point.
//! Parameters and Return Value
/// Use VK_PIPELINE_BIND_POINT_COMPUTE for this example. Bind matching descriptor sets before
/// dispatch.
/// Returns void. Validation layers diagnose many invalid recording states.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! ================================================================
//! [7.03.12] vkCmdDispatch
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR void VKAPI_CALL vkCmdDispatch(VkCommandBuffer commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ);
///
//! Core Definition
/// Records execution of workgroups. Shader local size determines invocations per group.
//! Parameters and Return Value
/// Pass group counts within device limits. Round up safely and bounds-check inside the kernel.
/// Returns void. Execution occurs after queue submission.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! ================================================================
//! [7.03.13] vkCmdPipelineBarrier2
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR void VKAPI_CALL vkCmdPipelineBarrier2(VkCommandBuffer commandBuffer, const VkDependencyInfo* pDependencyInfo);
///
//! Core Definition
/// Records synchronization2 barriers for execution and memory dependencies and applicable layout
/// changes.
//! Parameters and Return Value
/// Specify producer and consumer stage/access scopes and resource ranges. Use explicit ownership
/// transfers when queue families differ.
/// Returns void. A barrier and a fence solve different parts of the dependency.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! ================================================================
//! [7.03.14] vkQueueSubmit2
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkQueueSubmit2(VkQueue queue, uint32_t submitCount, const VkSubmitInfo2* pSubmits, VkFence fence);
///
//! Core Definition
/// Submits command buffers with synchronization2 semaphore metadata and an optional completion
/// fence.
//! Parameters and Return Value
/// Provide valid submission arrays and an unsignaled fence or null. Externally synchronize queue
/// access.
/// Returns VkResult. Success queues work. Wait before consuming host-visible output.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! Presentation and Portability

//! ================================================================
//! [7.03.15] vkAcquireNextImageKHR
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkAcquireNextImageKHR(VkDevice device, VkSwapchainKHR swapchain, uint64_t timeout, VkSemaphore semaphore, VkFence fence, uint32_t* pImageIndex);
///
//! Core Definition
/// Acquires a swapchain image and schedules the supplied availability synchronization.
//! Parameters and Return Value
/// Provide a valid swapchain, timeout, unsignaled semaphore or fence, and image-index output.
/// Handles success, VK_SUBOPTIMAL_KHR, VK_ERROR_OUT_OF_DATE_KHR and timeout distinctly.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! ================================================================
//! [7.03.16] vkQueuePresentKHR
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkQueuePresentKHR(VkQueue queue, const VkPresentInfoKHR* pPresentInfo);
///
//! Core Definition
/// Queues presentation of an acquired swapchain image, waiting on the specified binary semaphore.
//! Parameters and Return Value
/// Pass a presentation-capable queue and matching image indices, swapchains and wait semaphores.
/// Returns VkResult. Queue submit fences alone do not establish that presentation consumed a
/// semaphore.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp

//! ================================================================
//! [7.03.17] MoltenVK Portability Profile
/// Header / Library  <vulkan/vulkan.h> · Vulkan::Vulkan
///
//! Signature / Prototype
/// // VK_KHR_portability_enumeration and VK_KHR_portability_subset.
///
//! Core Definition
/// Exposes a Vulkan portability implementation over Metal with an advertised feature subset.
//! Parameters and Return Value
/// Enable the enumeration extension and create flag if supported. Enable the device
/// portability-subset extension when advertised.
/// Discover the actual exposed features. MoltenVK is a separate dependency and deployment choice.
//# Complete example  Guide/Examples/vulkan_gemm/main.cpp
