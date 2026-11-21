//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.10] vkCreateComputePipelines
//! ============================================================================
/// Index category: Compute Setup
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkCreateComputePipelines(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkComputePipelineCreateInfo* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines);

//! Definition and cost
/// Builds compute pipeline state from stage and pipeline layout. Driver compilation can incur
/// startup latency.

//! Parameters, return value and failure states
/// Supply valid arrays, entry point, layouts and optional cache. Capture failure and release any
/// successful handles.
/// Returns VkResult and pipeline handles for successful outputs.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_10
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.10-vkCreateComputePipelines/Example.cpp
